const $ = (id) => document.getElementById(id);
const icons = {Books:"📚",Movies:"🎬",Songs:"🎵",Music:"🎧",Games:"🎮",Magazines:"📰","Research Papers":"📄",Documentaries:"📽️"};
let media=[],members=[],loans=[];

async function sync(action, fields) {
  try {
    const response = await fetch('/api', action ? {
      method:'POST', headers:{'Content-Type':'application/json'},
      body:JSON.stringify({action,fields})
    } : {});
    const data = await response.json();
    if (!response.ok) throw Error(data.error);
    ({media,members,loans}=data);
    render();
    return true;
  } catch(error) {
    alert('LibraNova — '+error.message);
    return false;
  }
}
function toast(message){const t=$("toast");t.textContent=message;t.classList.add("show");setTimeout(()=>t.classList.remove("show"),2300);}
function escapeHTML(value){return String(value).replace(/[&<>"']/g,c=>({"&":"&amp;","<":"&lt;",">":"&gt;",'"':"&quot;","'":"&#39;"}[c]));}
function go(page){document.querySelectorAll(".page").forEach(x=>x.classList.remove("active"));$(page+"-page").classList.add("active");document.querySelectorAll(".nav-link").forEach(x=>x.classList.toggle("active",x.dataset.page===page));$("page-title").textContent=page[0].toUpperCase()+page.slice(1);render();}
document.querySelectorAll(".nav-link").forEach(b=>b.addEventListener("click",()=>go(b.dataset.page)));
document.querySelectorAll("[data-go]").forEach(b=>b.addEventListener("click",()=>go(b.dataset.go)));
function openDialog(id){$(id).showModal();}
document.querySelectorAll("[data-close]").forEach(b=>b.addEventListener("click",()=>$(b.dataset.close).close()));
function mediaDialog(item) {
  const form=$("media-form");
  form.reset();
  form.dataset.id=item ? item.id : "";
  form.querySelector("h2").textContent=item ? "Edit media item" : "Add media item";
  form.elements.type.disabled=Boolean(item);
  if (item) {
    for (const input of form.elements)
      if (input.name) input.value=item[input.name];
  }
  openDialog("media-dialog");
}
$("quick-add").onclick=$("catalogue-add").onclick=()=>mediaDialog();
$("add-member").onclick=()=>openDialog("member-dialog");
$("new-transaction").onclick=()=>{fillTransactionOptions();openDialog("transaction-dialog");};

for (const [name,operation] of [["media","add"],["member","member"],["transaction","checkout"]]) {
  const form=$(name+"-form");
  form.onsubmit=async event=>{
    event.preventDefault();
    const fields=Object.fromEntries(new FormData(form));
    if(form.dataset.id) fields.id=form.dataset.id;
    const button=form.querySelector('[type=submit]');
    button.disabled=true;
    if(await sync(fields.id ? "edit" : operation,fields)){
      form.reset();
      $(name+"-dialog").close();
      toast("Saved to the library.");
    }
    button.disabled=false;
  };
}
function fillTransactionOptions(){
  $("transaction-media").innerHTML=media.filter(x=>x.available>0).map(x=>`<option value="${x.id}">#${x.id} · ${escapeHTML(x.title)} (${x.type})</option>`).join("");
  $("transaction-member").innerHTML=members.map(x=>`<option value="${x.id}">#${x.id} · ${escapeHTML(x.name)}</option>`).join("");
}
function categoryCounts(){return media.reduce((o,m)=>(o[m.category]=(o[m.category]||0)+1,o),Object.create(null));}
function renderDashboard(){
  $("stat-total").textContent=media.length;$("stat-physical").textContent=media.filter(x=>x.type==="Physical").length;$("stat-digital").textContent=media.filter(x=>x.type==="Digital").length;$("stat-available").textContent=media.reduce((s,x)=>s+x.available,0);
  const counts=categoryCounts();$("category-cards").innerHTML=Object.entries(counts).map(([c,n])=>`<article class="category-card"><div class="emoji">${Object.hasOwn(icons,c)?icons[c]:"🗂️"}</div><h3>${escapeHTML(c)}</h3><p>${n} media record${n===1?"":"s"}</p></article>`).join("")||'<p class="empty">No categories yet. Add your first media item.</p>';
  $("recent-table").innerHTML=media.slice(-5).reverse().map(m=>`<tr><td><b>${escapeHTML(m.title)}</b></td><td>${escapeHTML(m.category)}</td><td>${escapeHTML(m.creator)}</td><td><span class="tag ${m.type.toLowerCase()}">${m.type}</span></td><td>${m.available}/${m.copies}</td></tr>`).join("")||'<tr><td colspan="5" class="empty">No media records.</td></tr>';
}
function renderCatalogue(){
  const categories=[...new Set(media.map(x=>x.category))].sort(),filter=$("category-filter").value,type=$("type-filter").value,q=$("search-input").value.toLowerCase();
  const old=$("category-filter").value;$("category-filter").innerHTML='<option value="">All categories</option>'+categories.map(c=>`<option>${escapeHTML(c)}</option>`).join("");$("category-filter").value=categories.includes(old)?old:"";
  const rows=media.filter(m=>(!categories.includes(filter)||m.category===filter)&&(!type||m.type===type)&&[m.title,m.creator,m.category].some(v=>v.toLowerCase().includes(q)));
  $("catalogue-table").innerHTML=rows.map(m=>`<tr><td>#${m.id}</td><td><b>${escapeHTML(m.title)}</b><br><span class="muted">${escapeHTML(m.creator)}</span></td><td>${escapeHTML(m.category)}</td><td>${escapeHTML(m.format)} / ${escapeHTML(m.platform)}</td><td><span class="tag ${m.type.toLowerCase()}">${m.type}</span></td><td>${m.available}/${m.copies}</td><td><button class="small-action" data-edit="${m.id}">Edit</button> <button class="small-action" data-delete="${m.id}">Remove</button></td></tr>`).join("")||'<tr><td colspan="7" class="empty">No matching media found.</td></tr>';
  document.querySelectorAll("[data-edit]").forEach(b=>{
    b.onclick=()=>mediaDialog(media.find(m=>m.id===Number(b.dataset.edit)));
  });
  document.querySelectorAll("[data-delete]").forEach(b=>{
    b.onclick=()=>{
      if(confirm("Remove this record from the catalogue?")) sync("remove",{id:b.dataset.delete});
    };
  });
}
function renderMembers(){$("members-table").innerHTML=members.map(m=>`<tr><td>#${m.id}</td><td>${escapeHTML(m.name)}</td><td>${escapeHTML(m.email)}</td></tr>`).join("")||'<tr><td colspan="3" class="empty">No members registered.</td></tr>';}
function renderTransactions(){
  $("transactions-table").innerHTML=loans.map(l=>`<tr><td>#${l.id}</td><td>#${l.mediaId}</td><td>#${l.memberId}</td><td>${l.mode}</td><td>${l.due}</td><td><span class="tag">${l.returned?"Closed":"Open"}</span></td><td>${!l.returned?`<button class="small-action" data-return="${l.id}">${l.mode==="Physical loan"?"Return":"End access"}</button>`:"—"}</td></tr>`).join("")||'<tr><td colspan="7" class="empty">No transactions yet.</td></tr>';
  document.querySelectorAll("[data-return]").forEach(b=>{
    b.onclick=()=>sync("close",{id:b.dataset.return});
  });
}
function renderReports(){
  const counts=categoryCounts(),physical=media.filter(x=>x.type==="Physical").length,digital=media.filter(x=>x.type==="Digital").length;
  const cards=[["Total catalogue records",media.length],["Physical records",physical],["Digital records",digital],["Total copies / licences",media.reduce((s,m)=>s+m.copies,0)],["Available copies / licences",media.reduce((s,m)=>s+m.available,0)],["Open transactions",loans.filter(x=>!x.returned).length]];
  $("report-grid").innerHTML=cards.map(([label,value])=>`<article class="report-card"><span>${label}</span><strong>${value}</strong></article>`).join("")+Object.entries(counts).map(([c,n])=>`<article class="report-card"><span>${escapeHTML(c)} category</span><strong>${n}</strong><span>media records</span></article>`).join("");
}
function render(){renderDashboard();renderCatalogue();renderMembers();renderTransactions();renderReports();}
$("search-input").addEventListener("input",renderCatalogue);$("category-filter").addEventListener("change",renderCatalogue);$("type-filter").addEventListener("change",renderCatalogue);
sync();
