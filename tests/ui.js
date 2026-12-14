// Exercise real frontend code over HTTP with minimal stand-ins for browser controls.
const assert = require('node:assert/strict');
const vm = require('node:vm');
const url='http://127.0.0.1:8765';
(async()=>{
  const html=await (await fetch(url)).text();
  const js=await (await fetch(url+'/app.js')).text();
  assert.ok((await fetch(url+'/style.css')).ok);
  const nodes={};
  for(const [,id] of html.matchAll(/id="([^"]+)"/g))
    nodes[id]={value:'',dataset:{},addEventListener(){},querySelector(){return {}},
      close(){},reset(){},classList:{add(){},remove(){}}};
  const context=vm.createContext({
    document:{getElementById:id=>nodes[id],querySelectorAll:()=>[]},
    FormData:class {constructor(form){return Object.entries(form.fields)}},
    setTimeout(){},alert(message){throw Error(message)},
    fetch:(path,opts)=>fetch(url+path,{...opts,headers:{...opts?.headers,Origin:url}})
  });
  await vm.runInContext(js,context);
  assert.equal(nodes['stat-total'].textContent,4);
  async function submit(name,fields,id=''){
    const form=nodes[name+'-form'];
    form.fields=fields;
    form.dataset.id=id;
    await form.onsubmit({preventDefault(){}});
  }
  const item={title:'Unique <tag>',creator:'Student',category:'Podcasts',type:'Physical',year:2026,copies:1};
  await submit('media',item);
  nodes['search-input'].value='unique';
  nodes['category-filter'].value='Podcasts';
  vm.runInContext('renderCatalogue()',context);
  assert.match(nodes['catalogue-table'].innerHTML,/Unique &lt;tag&gt;/);
  assert.doesNotMatch(nodes['catalogue-table'].innerHTML,/Books/);
  await submit('media',{...item,title:'Unique edited'},6);
  assert.match(nodes['catalogue-table'].innerHTML,/Unique edited/);
  await submit('member',{name:'Reader',email:'reader@example.org'});
  await submit('transaction',{mediaId:6,memberId:2,mode:'Physical loan',days:3});
  assert.match(nodes['transactions-table'].innerHTML,/data-return="4"/);
  await context.sync('close',{id:4});
  await context.sync('remove',{id:6});
  assert.equal(nodes['stat-total'].textContent,4);
  console.log('Frontend JavaScript and HTTP passed with simulated controls');
})().catch(err=>{console.error(err);process.exitCode=1});
