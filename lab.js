const sources = {"palindromes": "https://github.com/mehpro94/Projets-C-ESIEA/tree/main/Projet%20Semestre%201/Palindromes", "automate": "https://github.com/mehpro94/Projets-C-ESIEA/tree/main/Projet%20Semestre%201/Automate%20cellulaire", "vaisseaux": "https://github.com/mehpro94/Projets-C-ESIEA/tree/main/Projet%20Semestre%201/Vaisseaux", "bigbinary": "https://github.com/mehpro94/Projets-C-ESIEA/tree/main/Projet%20Semestre%202/BigBinary", "potoos": "https://github.com/mehpro94/Projets-C-ESIEA/tree/main/InterSemestriel/Potoos"};
const $=s=>document.querySelector(s),all=s=>[...document.querySelectorAll(s)];
const icon=id=>'<svg aria-hidden="true"><use href="#'+id+'"/></svg>';
const semesters={s1:"Semestre 1",s2:"Semestre 2",inter:"Intersemestre"};
const catalogue={
  eipr:['EIPR','pst'],
  bigbinary:['BigBinary','s2','Additionner deux grands nombres en parcourant leurs bits un à un.','#ad63ff','0 0'],
  automate:['Automate cellulaire','s1','Faire évoluer une grille de cellules selon un seuil de survie.','#34dfb9','50% 0'],
  palindromes:['Produits palindromes','s1','Trouver les plus grands produits qui se lisent dans les deux sens.','#ffa337','100% 0'],
  vaisseaux:['Vaisseaux','s1','Explorer un jeu de tirs sur une grille à deux colonnes, en deux niveaux.','#ff437c','0 100%'],
  potoos:['Potoos','inter','Réordonner des profils binaires en conservant leurs indices de départ.','#61bfff','50% 100%']
};
function theme(light){
  document.documentElement.classList.toggle('light',light);
  $('#theme').innerHTML=icon(light?'moon':'sun');
  $('#theme').setAttribute('aria-label','Activer le thème '+(light?'sombre':'clair'));
  $('meta[name=theme-color]').content=light?'#f4f6ff':'#03040d';
}
try{theme(localStorage.mzStyle==='light')}catch{}
$('#theme').onclick=()=>{
  const light=!document.documentElement.classList.contains('light');
  theme(light);try{localStorage.mzStyle=light?'light':'dark'}catch{}
};
function menu(open){
  $('#nav').classList.toggle('show',open);$('#menu').setAttribute('aria-expanded',open);
}
$('#menu').onclick=()=>menu(!$('#nav').classList.contains('show'));
document.addEventListener('click',e=>{if(!e.target.closest('#menu'))menu(false)});
const nav=all('nav a');
function track(){
  let current=nav.filter(a=>$(a.hash).getBoundingClientRect().top<=window.innerHeight*.32).pop()||nav[0];
  if(innerHeight+scrollY>=document.documentElement.scrollHeight-4)current=nav.at(-1);
  nav.forEach(a=>{if(a===current)a.setAttribute('aria-current','location');else a.removeAttribute('aria-current')});
}
window.addEventListener('scroll',track,{passive:true});
function card(key,name,period,desc,tone,pos){
  const el=document.createElement(key?'button':'a');
  el.className='card';el.style.setProperty('--tone',tone);el.style.setProperty('--pos',pos);
  if(key){el.dataset.open=key;el.dataset.period=period;el.setAttribute('aria-haspopup','dialog')}
  else {el.href='https://github.com/mehpro94/Projets-C-ESIEA';el.target='_blank';el.rel='noopener'}
  el.innerHTML='<span class="art"><i></i></span><span class="meta"><small>'+(key?semesters[period]+' · C':'GitHub · Dépôt public')+'</small><strong>'+name+'<span class="plus">'+icon(key?'plus':'github')+'</span></strong><span>'+desc+'</span></span>';
  $('#cards').append(el);
}
for(const [key,data] of Object.entries(catalogue))if(key!=='eipr')card(key,...data);
card(null,'Dépôt des projets C','','Consulter les programmes originaux, les tests et les instructions de compilation sur GitHub.','#415dff','100% 100%');
all('.filters button').forEach(button=>button.onclick=()=>{
  const filter=button.dataset.filter;
  all('.filters button').forEach(b=>b.setAttribute('aria-pressed',String(b===button)));
  all('.card').forEach(c=>c.hidden=filter!=='all'&&filter!==c.dataset.period);
});
track();
const dialog=$('#project'),shell=$('#shell'),demo=$('#demo'),files=$('#files');
all('dialog').forEach(d=>{
  d.querySelector('.close').onclick=()=>d.close();
  d.addEventListener('click',e=>{if(e.target!==d)return;let r=d.getBoundingClientRect();if(e.clientX<r.left||e.clientX>r.right||e.clientY<r.top||e.clientY>r.bottom)d.close()});
});
function view(which){
  all('.views button').forEach(b=>b.setAttribute('aria-pressed',String(b.dataset.view===which)));
  demo.hidden=which!=='demo';files.hidden=!demo.hidden;
}
all('.views button').forEach(b=>b.onclick=()=>view(b.dataset.view));
function openProject(key){
  const [name,period]=catalogue[key], p=projects[key];
  $('#titre').textContent=name;
  const pst=key==='eipr';
  $('#repo').hidden=pst;
  $('.views [data-view="files"]').textContent=pst?'Le projet':'Code C';
  $('.views [data-view="demo"]').textContent=pst?'Plan de salle':'Démo';
  if(pst){
    $('#cat').textContent='ESIEA · PST de deuxième année';
    $('#detail').textContent='Écosystème Intelligent pour les Restaurateurs, réalisé à quatre en partenariat avec le Beef Grill d’Alfortville, avec l’aide de Google AI Studio. Cette simulation est fictive et ne transmet aucune donnée au restaurant.';
    $('#repo').removeAttribute('href');
    files.innerHTML='<div class="story"><h3>Du choix de la table au service</h3><p>EIPR est notre projet scientifique et technique de deuxième année de prépa intégrée à l’ESIEA Paris. Notre équipe de quatre étudiants a développé cette application en partenariat avec le Beef Grill d’Alfortville, avec l’aide de Google AI Studio.</p><h3>Côté client</h3><p>Le client consulte les ingrédients et les allergènes. Il peut personnaliser un plat à emporter ou choisir une table en fonction de la date et de l’heure.</p><h3>Côté restaurant</h3><p>Le tableau de bord rassemble les réservations et les commandes. L’équipe peut enregistrer une commande sur place, changer son statut et imprimer un ticket.</p><h3>Choix techniques</h3><p>React et TypeScript structurent les écrans. Firebase Authentication permet la connexion Google et Firestore synchronise les données. Le code du projet reste privé.</p></div>';
    view('demo'); floorDemo();
    if(!dialog.open)dialog.showModal();
    dialog.scrollTop=0;return;
  }
  $('#cat').textContent=semesters[period]+' · Langage C';
  $('#detail').textContent=p.detail;
  $('#repo').href=sources[key];
  files.innerHTML='';
  for(const [path,code] of Object.entries(p.code)){
    const row=document.createElement('details'),head=document.createElement('summary'),pre=document.createElement('pre');
    head.textContent=(path.includes('/')?path.split('/')[0].replace('niveau','Niveau ')+' · ':'')+(path.endsWith('demo.c')?'Variante de démonstration':'Code original');
    pre.textContent=code;pre.tabIndex=0;
    row.append(head,pre);files.append(row);
  }
  files.firstChild.open=true;
  files.insertAdjacentHTML('beforeend','<p class="caption">Les originaux sont conservés à l’identique. Les variantes, tests et explications ont été préparés avec l’aide de l’IA.</p>');
  view('demo');demos[key]();
  demo.insertAdjacentHTML('beforeend','<p class="caption">Simulation JavaScript inspirée du code C, réalisée avec l’aide de l’IA.</p>');
  if(!dialog.open)dialog.showModal();dialog.scrollTop=0;
}
all('[data-open]').forEach(b=>b.onclick=()=>openProject(b.dataset.open));
const demos={
  bigbinary(){
    demo.innerHTML='<form><label>Premier nombre binaire<input type="text" inputmode="numeric" value="1011" maxlength="512" pattern="[01]+" title="Uniquement des 0 et des 1" required></label><label>Deuxième nombre binaire<input type="text" inputmode="numeric" value="0101" maxlength="512" pattern="[01]+" title="Uniquement des 0 et des 1" required></label><button class="btn primary">Additionner</button><output></output></form>';
    const form=demo.querySelector('form');
    function add(){const [a,b]=all('#demo input').map(i=>BigInt('0b'+i.value));$('#demo output').textContent=(a+b).toString(2)+' en binaire\n'+(a+b)+' en décimal'};
    form.onsubmit=e=>{e.preventDefault();add()};add();
  },
  palindromes(){
    demo.innerHTML='<form><label>Borne maximale N<input type="number" min="1" max="1000000" required value="1000000"></label><button class="btn primary">Calculer</button><output></output></form>';
    const form=demo.querySelector('form');
    function compute(){
      const n=Number($('#demo input').value),best=[0,0,0],ans=['Aucun','Aucun','Aucun'];
      function test(k,z,a,b,c){
        if(z>best[k]&&z<=n&&String(z)===String(z).split('').reverse().join('')){
          best[k]=z;ans[k]=z+' = '+a+' × '+b+(c?' × '+c:'');
        }
      }
      for(let a=99;a>=10;a--)for(let b=a;b>=10;b--){
        test(0,a*b,a,b);for(let c=b;c>=10;c--)test(1,a*b*c,a,b,c);
      }
      for(let a=999;a>=100;a--)for(let b=a;b>=100;b--)test(2,a*b,a,b);
      $('#demo output').textContent=ans.map((s,i)=>['2 facteurs à 2 chiffres','3 facteurs à 2 chiffres','2 facteurs à 3 chiffres'][i]+'\n'+s).join('\n\n');
    }
    form.onsubmit=e=>{e.preventDefault();compute()};compute();
  },
  automate(){
    demo.innerHTML='<p>Clique sur les cellules pour modifier la grille, puis fais avancer la simulation.</p><div class="board"></div><label>Seuil de survie <b id="num">2</b><input type="range" min="0" max="5" value="2"></label><div class="actions"><button class="btn primary" id="step">Étape suivante</button><button class="btn" id="reset">Réinitialiser</button></div><output></output>';
    const range=$('#demo input'),start=[0,0,1,0,0,0,1,1,1,0,1,1,1,1,1,0,1,1,1,0,0,0,1,0,0];
    let state=start.slice(),gen=0;
    const board=$('.board');
    for(let i=0;i<25;i++){
      const b=document.createElement('button');b.setAttribute('aria-label','Ligne '+(1+Math.floor(i/5))+', colonne '+(i%5+1));
      b.onclick=()=>{state[i]=1-state[i];gen=0;show()};board.append(b);
    }
    function show(){
      state.forEach((v,i)=>{board.children[i].classList.toggle('on',!!v);board.children[i].setAttribute('aria-pressed',String(!!v))});
      $('#num').textContent=range.value;$('#demo output').textContent='Génération '+gen+' · Cellules actives : '+state.reduce((a,b)=>a+b);
    }
    range.oninput=show;
    $('#step').onclick=()=>{
      state=state.map((v,i)=>v+(i%5?state[i-1]:0)+(i%5<4?state[i+1]:0)+(state[i-5]||0)+(state[i+5]||0)>Number(range.value)?0:v);
      gen++;show();
    };
    $('#reset').onclick=()=>{state=start.slice();gen=0;range.value=2;show()};show();
  },
  vaisseaux(){
    demo.innerHTML='<p>Variante solo pour le portfolio. Retrouve les quatre vaisseaux en six tirs.</p><div class="board fleet"></div><output></output><div class="actions"><button class="btn" id="reset">Nouvelle grille</button></div>';
    function start(){
      const board=$('.fleet');board.replaceChildren();let shots=6,hits=0;
      const ships=new Set();
      while(ships.size<4)ships.add(Math.floor(Math.random()*10));
      $('#demo output').textContent='6 tirs restants · 0 / 4 touchés';
      for(let i=0;i<10;i++){
        const b=document.createElement('button');b.textContent=String.fromCharCode(65+i%2)+(Math.floor(i/2)+1);
        b.onclick=()=>{
          shots--;b.disabled=true;const hit=ships.has(i);if(hit)hits++;
          b.className=hit?'hit':'miss';b.textContent=hit?'Touché':'Manqué';
          $('#demo output').textContent=hits===4?'Bravo, les quatre vaisseaux sont touchés !':shots?'Tirs restants : '+shots+' · '+hits+' / 4 touchés':'Fin de partie · '+hits+' / 4 touchés';
          if(!shots||hits===4)Array.from(board.children).forEach((el,k)=>{if(!el.disabled&&ships.has(k)){el.textContent='Vaisseau';el.className='on'}el.disabled=true});
        };board.append(b);
      }
    }
    $('#reset').onclick=start;start();
  },
  potoos(){
    demo.innerHTML='<p>Chaque profil contient trois bits. Clique sur un profil pour changer sa valeur et observe la permutation des indices.</p><div class="records"></div><output></output><div class="actions"><button class="btn" id="reset">Réinitialiser</button></div>';
    let rows=[2,1,7,3];
    function sort(a){
      if(a.length<2)return a;
      const m=Math.ceil(a.length/2),l=sort(a.slice(0,m)),r=sort(a.slice(m)),out=[];
      while(l.length&&r.length){
        const x=l[0].key,y=r[0].key;
        out.push(((x<111&&y<111&&x<y)||(x<100&&y>=111))?l.shift():r.shift());
      }
      return out.concat(l,r);
    }
    const records=$('.records');
    rows.forEach((v,i)=>{const b=document.createElement('button');b.onclick=()=>{rows[i]=(rows[i]+1)%8;draw()};records.append(b)});
    function draw(){
      const keys=rows.map((n,i)=>{const s=n.toString(2).padStart(3,'0');records.children[i].innerHTML='<span>i = '+i+'</span><b>'+s+'</b>';return {key:Number(s),i}});
      const order=sort(keys);
      $('#demo output').textContent='Indices après tri   '+order.map(o=>o.i).join('   ')+'\nProfils   '+order.map(o=>String(o.key).padStart(3,'0')).join('  ');
    }
    $('#reset').onclick=()=>{rows=[2,1,7,3];draw()};draw();
  }
};
const log=$('#log'),entry=$('#entry'),historyList=[];
let position=0;
function print(line,cls){
  let p=document.createElement('p');p.textContent=line;if(cls)p.className=cls;log.append(p);return p;
}
function execute(line){
  let cmd=line.trim().toLowerCase().normalize('NFD').replace(/[\u0300-\u036f]/g,'');
  if(!cmd)return;
  historyList.push(line);position=historyList.length;print('mehdi:~$ '+line,'typed');entry.value='';
  if(cmd==='aide'||cmd==='help')print('profil · projets · competences · parcours · github · effacer · quitter\nTape le nom d’un projet pour ouvrir sa fiche.');
  else if(cmd==='profil'||cmd==='whoami') print('Mehdi Zermani — Étudiant en BTS SIO SISR.\nC, Python, SQL, développement web en équipe, systèmes et réseaux.');
  else if(cmd==='projets'||cmd==='ls'){
    for(const [key,[title]] of Object.entries(catalogue)){
      const b=document.createElement('button');b.textContent=key+'  /  '+title;b.onclick=()=>{shell.close();openProject(key)};log.append(b);
    }
  }else if(cmd==='github'){
    let a=document.createElement('a');a.textContent='github.com/mehpro94/Projets-C-ESIEA';a.href='https://'+a.textContent;a.target='_blank';a.rel='noopener';log.append(a);
  }else if(cmd==='effacer'||cmd==='clear')log.replaceChildren();
  else if(cmd==='quitter'||cmd==='exit')shell.close();
  else if(['accueil','parcours','competences'].includes(cmd)){shell.close();location.hash=cmd}
  else{
    const key=["pst","beef-grill","beef","beef grill"].includes(cmd)?"eipr":Object.keys(catalogue).find(k=>cmd===k||cmd===catalogue[k][0].toLowerCase());
    if(key){shell.close();openProject(key)}
    else print('Commande inconnue. Tape aide pour afficher les commandes.');
  }
  log.scrollTop=log.scrollHeight;if(shell.open)entry.focus();
}
for(const k of ['aide','profil','projets','parcours','github','effacer']){
  const b=document.createElement('button');b.textContent=k;b.onclick=()=>execute(k);$('#commands').append(b);
}
$('#console').onsubmit=e=>{e.preventDefault();execute(entry.value)};
entry.onkeydown=e=>{
  if(['ArrowUp','ArrowDown'].includes(e.key)){e.preventDefault();position=Math.max(0,Math.min(historyList.length,position+(e.key==='ArrowUp'?-1:1)));entry.value=historyList[position]||''}
};
function terminal(){
  if(!log.childNodes.length)print('Bienvenue sur mon portfolio.\nTape projets pour découvrir EIPR et mes programmes en C ou aide pour voir les commandes.');
  shell.showModal();entry.focus();
}
all('.openTerminal').forEach(b=>b.onclick=terminal);
document.addEventListener('keydown',e=>{
  if(e.key==='Escape')menu(false);
  if(e.key==='/'&&!dialog.open&&!shell.open&&!e.ctrlKey&&!e.metaKey){e.preventDefault();terminal()}
});

function floorDemo(){
  const tables=[1,2,3,4,6,8,5,7,9], capacity=t=>[4,6,8].includes(t)?2:4;
  const hours=['19 h 00','19 h 30','20 h 00'], taken=[[1,4,9],[2,8],[3,5,6]];
  let slot=1,selected=0;
  demo.innerHTML=`<div class="slots" role="group" aria-label="Heure du repas">${hours.map(h=>'<button>'+h+'</button>').join('')}</div>
    <div class="floor" role="group" aria-label="Tables du restaurant">${tables.map(n=>'<button><b>Table '+n+'</b><span></span></button>').join('')}</div>
    <output aria-live="polite"></output><div class="actions"><button id="book" class="btn primary" disabled>Simuler la réservation</button><button id="again" class="btn">Réinitialiser</button></div>`;
  const times=all('.slots button'), seats=all('.floor button'),book=$('#book');
  function draw(msg){
    times.forEach((b,i)=>b.setAttribute('aria-pressed',String(i===slot)));
    seats.forEach((b,i)=>{
      const n=tables[i];
      b.disabled=taken[slot].includes(n);
      b.setAttribute('aria-pressed',String(n===selected));
      b.lastChild.textContent=b.disabled?'Occupée':capacity(n)+' places';
    });
    book.disabled=!selected;
    const free=9-taken[slot].length;
    $('#demo output').textContent=msg || (selected?'Table '+selected+' · '+capacity(selected)+' places à '+hours[slot]:free?free+(free===1?' table libre':' tables libres')+' à '+hours[slot]+'. Choisissez une table.':'Salle complète. Essayez un autre horaire.');
  }
  times.forEach((b,i)=>b.onclick=()=>{slot=i;selected=0;draw()});
  seats.forEach((b,i)=>b.onclick=()=>{selected=tables[i];draw()});
  book.onclick=()=>{
    if(!selected)return;
    const n=selected;
    taken[slot].push(n);selected=0;
    draw('Simulation réussie. La table '+n+' est occupée à '+hours[slot]+'. Essayez un autre créneau.');
    times[slot].focus({preventScroll:true});
  };
  $('#again').onclick=()=>{floorDemo();$('#again').focus({preventScroll:true})};
  draw();
}
function showFeatured(){
  if(!['#eipr','#beef-grill'].includes(location.hash))return;
  $('.filters [data-filter="all"]').click();
  $('#eipr').scrollIntoView({block:'center',behavior:'instant'});
  openProject('eipr');
}
window.addEventListener('hashchange',showFeatured);
showFeatured();
