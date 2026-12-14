// Local HTTP adapter. Only C reads or writes the catalogue.
const http = require('node:http');
const fs = require('node:fs');
const path = require('node:path');
const {spawnSync} = require('node:child_process');
const exe = path.join(__dirname, process.platform === 'win32' ? 'libranova.exe' : 'libranova');
const host = '127.0.0.1:8765';

function run(action, fields = []) {
  const result = spawnSync(exe, [action], {
    cwd: __dirname, input: fields.length ? fields.join('\n')+'\n' : undefined, encoding:'utf8',
    timeout: 10000, maxBuffer: 8*1024*1024
  });
  if (result.error) throw Error('Check the GCC build and executable. '+result.error.message);
  if (result.status !== 0) {
    if (result.status === 2) throw Error('Storage error. Check data files and permissions.');
    throw Error(result.stderr.trim() || result.stdout.trim().split('\n').pop() || 'Request failed');
  }
  return result.stdout;
}

function change(action, f) {
  function number(key, min=1, max=100000000) {
    const n = Number(f[key]);
    if (!Number.isInteger(n) || n<min || n>max) throw Error('Invalid '+key);
    return n;
  }
  function field(key, limit, fallback='') {
    const value = String(f[key] ?? '').trim() || fallback;
    if (!value || /[\x00-\x1f]/.test(value) || Buffer.byteLength(value)>limit)
      throw Error(key+' needs 1–'+limit+' bytes without control characters.');
    return value;
  }
  switch(action) {
    case 'add':
    case 'edit': {
      const fields = [field('title',99),field('creator',79),field('category',39),
        field('format',39,'Unspecified'),field('platform',39,'N/A'),number('year',1000,2100)];
      if (action==='edit') fields.unshift(number('id'));
      else fields.push(numberFor(f.type,'Physical','Digital'));
      fields.push(number('copies',1,100000));
      return run(action,fields);
    }
    case 'member': return run(action,[field('name',79),field('email',79)]);
    case 'checkout': return run(action,[number('mediaId'),number('memberId'),
      numberFor(f.mode,'Physical loan','Digital access'),number('days',1,365)]);
    case 'remove':
    case 'close': return run(action,[number('id')]);
    default: throw Error('Unknown action');
  }
}
function numberFor(value, first, second) {
  if (value===first) return 1;
  if (value===second) return 2;
  throw Error('Invalid mode');
}

function catalogue() {
  const media=[], members=[], loans=[];
  for (const line of run('list').split(/\r?\n/)) {
    const [kind,id,a,b,c,d,e,y,type,count,available] = line.split('\t');
    if (kind==='M') media.push({id:+id,title:a,creator:b,category:c,format:d,platform:e,
      year:+y,type,copies:+count,available:+available});
    if (kind==='U') members.push({id:+id,name:a,email:b});
    if (kind==='L') loans.push({id:+id,mediaId:+a,memberId:+b,mode:c,due:d,returned:e==='1'});
  }
  return {media,members,loans};
}

const pages = new Map([['/',['index.html','text/html']],['/app.js',['app.js','text/javascript']],
  ['/style.css',['style.css','text/css']]]);
http.createServer(async (req,res)=>{
  res.setHeader('Cache-Control','no-store');
  res.setHeader('X-Frame-Options','DENY');
  if (req.headers.host!==host) { res.writeHead(403); return res.end(); }
  if (req.method==='GET' && pages.has(req.url)) {
    const [name,mime]=pages.get(req.url);
    res.setHeader('Content-Type',mime+'; charset=utf-8');
    return res.end(fs.readFileSync(path.join(__dirname,'frontend',name)));
  }
  res.setHeader('Content-Type','application/json');
  try {
    if (req.url!=='/api') throw Error('Invalid path');
    if (req.method==='POST') {
      if (req.headers.origin!=='http://'+host || req.headers['content-type']!=='application/json')
        throw Error('Open the local dashboard first.');
      let body='';
      req.setEncoding('utf8');
      for await (const chunk of req) {
        body+=chunk;
        if (body.length>8192) throw Error('Request too large');
      }
      const {action,fields}=JSON.parse(body);
      change(action,fields);
    } else if (req.method!=='GET') throw Error('Invalid method');
    res.end(JSON.stringify(catalogue()));
  } catch(err) {
    res.statusCode=400;
    res.end(JSON.stringify({error:err.message}));
  }
}).listen(8765,'127.0.0.1',()=>console.log('Open http://'+host+'  |  Ctrl+C to stop'));
