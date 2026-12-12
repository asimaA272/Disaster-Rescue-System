let manager, wasm;
let emergencies=[], vehicles=[], victims=[];
const $=id=>document.getElementById(id);
function say(s){$('msg').textContent=s;$('msg').style.display='block';}
function sync(){
 $('ec').textContent=manager.emergencyCount();$('vc').textContent=manager.vehicleCount();$('tc').textContent=manager.victimCount();
 const e=manager.emergencyList(),v=manager.vehicleList(),t=manager.victimList();
 $('elist').innerHTML=e.size()?Array.from(e).map(x=>`<div class="item">${escapeHtml(x)}</div>`).join(''):'<p class="note">No emergencies registered yet.</p>';
 $('vlist').innerHTML=v.size()?Array.from(v).map(x=>`<div class="item">${escapeHtml(x)}</div>`).join(''):'<p class="note">No vehicles registered yet.</p>';
 $('tlist').innerHTML=t.size()?Array.from(t).map(x=>`<div class="item">${escapeHtml(x)}</div>`).join(''):'<p class="note">No victims registered yet.</p>';
 fillSelect('assignE',emergencies.map(x=>[x.id,x.id+' — '+x.type]));
 fillSelect('assignV',vehicles.map(x=>[x.id,x.id+' — '+x.type]));
}
function fillSelect(id,items){const el=$(id),old=el.value;el.innerHTML=items.map(x=>`<option value="${escapeAttr(x[0])}">${escapeHtml(x[1])}</option>`).join('');if(items.some(x=>x[0]===old))el.value=old;}
function escapeHtml(s){return String(s).replace(/[&<>"']/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));}
function escapeAttr(s){return escapeHtml(s);}
function rebuild(){manager=new wasm.RescueManager();for(const e of emergencies)manager.addEmergency(e.id,e.type,e.location,e.severity,e.count,e.description);for(const v of vehicles)manager.addVehicle(v.id,v.type);for(const t of victims)manager.addVictim(t.name,t.condition);for(const e of emergencies)if(e.vehicleId){try{manager.assignVehicle(e.id,e.vehicleId);if(e.status==='In Progress')manager.startEmergency(e.id);if(e.status==='Completed')manager.completeEmergency(e.id);}catch(err){}}sync();}
function save(){localStorage.setItem('disasterRescueData',JSON.stringify({emergencies,vehicles,victims}));say('Data saved in this browser.');}
function load(){try{const d=JSON.parse(localStorage.getItem('disasterRescueData')||'{}');emergencies=d.emergencies||[];vehicles=d.vehicles||[];victims=d.victims||[];}catch(e){emergencies=[];vehicles=[];victims=[];}rebuild();}
$('addE').onclick=()=>{try{const e={id:$('eid').value.trim(),type:$('etype').value,location:$('loc').value.trim(),severity:+$('sev').value,count:+$('count').value,description:$('desc').value,status:'Registered',vehicleId:''};manager.addEmergency(e.id,e.type,e.location,e.severity,e.count,e.description);emergencies.push(e);sync();say('Emergency registered successfully.');$('eid').value='';$('loc').value='';$('desc').value='';}catch(e){say(e.message);}};
$('addV').onclick=()=>{try{const v={id:$('vid').value.trim(),type:$('vtype').value};manager.addVehicle(v.id,v.type);vehicles.push(v);sync();say('Vehicle added successfully.');$('vid').value='';}catch(e){say(e.message);}};
$('addT').onclick=()=>{try{const t={name:$('vname').value.trim(),condition:$('condition').value};manager.addVictim(t.name,t.condition);victims.push(t);sync();say('Victim registered successfully.');$('vname').value='';}catch(e){say(e.message);}};
$('assign').onclick=()=>{try{const eid=$('assignE').value,vid=$('assignV').value;manager.assignVehicle(eid,vid);const e=emergencies.find(x=>x.id===eid);e.vehicleId=vid;e.status='Resource Assigned';save();rebuild();say('Vehicle assigned.');}catch(e){say(e.message);}};
$('start').onclick=()=>{try{const id=$('assignE').value;manager.startEmergency(id);emergencies.find(x=>x.id===id).status='In Progress';save();rebuild();say('Operation started.');}catch(e){say(e.message);}};
$('complete').onclick=()=>{try{const id=$('assignE').value;manager.completeEmergency(id);emergencies.find(x=>x.id===id).status='Completed';const v=emergencies.find(x=>x.id===id).vehicleId;if(v){const vehicle=vehicles.find(x=>x.id===v);if(vehicle)vehicle.released=true;}save();rebuild();say('Operation completed; vehicle resources released.');}catch(e){say(e.message);}};
$('save').onclick=save;$('reset').onclick=()=>{if(confirm('Delete all saved project data?')){emergencies=[];vehicles=[];victims=[];localStorage.removeItem('disasterRescueData');rebuild();say('All records cleared.');}};
document.querySelectorAll('.tab').forEach(b=>b.onclick=()=>{document.querySelectorAll('.tab').forEach(x=>x.classList.toggle('active',x===b));['emergencies','vehicles','victims'].forEach(x=>$(x).hidden=x!==b.dataset.tab);});
Module().then(instance=>{wasm=instance;load();}).catch(err=>say('Could not load C++ WebAssembly module: '+err));
