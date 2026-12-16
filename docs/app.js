'use strict';
if(window.top!==window.self)throw Error('Open JoyGlide in a separate tab');
sessionStorage.removeItem('jg.secret');
const $=s=>document.getElementById(s);
let models,keys,actions,stickNames;
function localizeChoices(){
 models=[tr('Joy-Con 2 (R)'),tr('Joy-Con 2 (L)'),tr('Joy-Con 2 (L) + (R)'),tr('Nintendo Switch 2 Proコントローラー'),tr('Nintendo Switch Proコントローラー'),'Joy-Con (R)',tr('汎用パッド（Xbox・PS）'),'Joy-Con (L)','Joy-Con (L) + (R)'];
 keys=['Y','X','B','A',tr('SR 右'),tr('SL 右'),'R','ZR','−','＋',tr('R押し込み'),tr('L押し込み'),'HOME',tr('キャプチャー'),'C','','↓','↑','→','←',tr('SR 左'),tr('SL 左'),'L','ZL','GR','GL'];
 actions=[tr('なし'),tr('左クリック'),tr('右クリック'),tr('中央クリック'),tr('押している間スクロール'),tr('前のタブ'),tr('次のタブ'),tr('戻る'),tr('進む'),tr('タブを閉じる'),tr('新しいタブ'),'Return','Space','Esc','↑','↓','←','→','Page Up','Page Down',tr('拡大'),tr('縮小'),tr('コピー'),tr('ペースト'),tr('取り消す'),tr('キーを記録…')];
 stickNames=[tr('カーソル移動'),tr('縦スクロール'),tr('無効')];
 actions[29]=tr('音量を上げる');actions[30]=tr('音量を下げる');actions[31]=tr('次のアプリへ');actions[32]=tr('スクロール切替');
 $('model').replaceChildren();options($('model'),models);
 $('stepType').replaceChildren();
 actions.forEach((name,i)=>{if(i>0&&i!==4&&i<25)$('stepType').add(new Option(name,i))});
}
function buttonName(i){
 if(i===10||i===11)return i===10?tr('Rスティックボタン'):tr('Lスティックボタン');
 if(i>=16&&i<=19)return tr('方向ボタン')+' '+keys[i];
 return keys[i]+tr('ボタン')+(i>=24?tr('（背面）'):'');
}
const masks=[0x56ff,0xff2900,0xff7fff,0x3cf7fcf,0xcf3fcf,0x16ff,0xcf3fcf,0xff2900,0xff3fff],order=[7,23,6,22,3,2,1,0,17,16,19,18,10,11,9,8,12,14,13,4,5,20,21,24,25],
cache='jg4.',store=(k,v)=>localStorage.setItem(cache+k,JSON.stringify(v)),get=k=>JSON.parse(localStorage.getItem(cache+k)||'null');
const layout=m=>({5:0,7:1,8:2})[m]??m;
function defaults(m){
 const buttons=Array(26).fill(0),gestures=Array.from({length:3},()=>Array(26).fill(0));
 const side=layout(m),left=side===1;
 const [,x,b,a]=left?[19,17,16,18]:[0,1,2,3];
 buttons[a]=1;buttons[left?23:7]=32;
 for(const i of [10,11])if(masks[m]&(1<<i))buttons[i]=[48,0,'Tab'];
 for(const i of [8,9])if(masks[m]&(1<<i)){buttons[i]=31;gestures[2][i]=6;}
 gestures[2][x]=29;gestures[2][b]=30;
 return {mode:m,buttons,gestures,modifier:left?22:6,includeGestures:true,
   sticks:[side===0?2:left?0:1,left?2:0],speed:19,wheel:15,reverse:false}
}
let c=get('draft')||defaults(0),selected=layout(c.mode)===1?18:3,recording=null,secret='',timer,lastKeys=0;

const active=i=>!!(masks[c.mode]&(1<<i));
function msg(t){$('toast').textContent=t;$('toast').hidden=false;clearTimeout(timer);timer=setTimeout(()=>$('toast').hidden=true,4200)}
let layer=0, targets={}, targetMode=-1;
const bindings=()=>layer?c.gestures[layer-1]:c.buttons;
function prepare(){
 c.scope??='';
 c.modifier??=order.filter(active).sort((a,b)=>a-b)[0];
 c.gestures??=Array.from({length:3},()=>Array(26).fill(0));
}
function draft(){

 store('draft',c);if(!c.scope)store('mode'+c.mode,c);$('hint').textContent=tr('下書き保存済み ・ 変更は「Macに反映」で有効になります')}
function button(label,fn){let b=document.createElement('button');b.textContent=label;b.onclick=fn;return b}
function options(el,arr){arr.forEach((x,i)=>el.add(new Option(x,i)))}
function diagram(){
 let svg='<svg viewBox="0 -24 500 414" xmlns="http://www.w3.org/2000/svg"><defs><linearGradient id="body" x2=".9" y2=".5"><stop stop-color="#4b5060"/><stop offset=".12" stop-color="#333846"/><stop offset=".8" stop-color="#202430"/><stop offset="1" stop-color="#141822"/></linearGradient><linearGradient id="cap" x2="0" y2="1"><stop stop-color="#4e5362"/><stop offset="1" stop-color="#232732"/></linearGradient><filter id="shadow" x="-50%" width="200%" y="-40%" height="210%"><feDropShadow dy="12" dx="3" stdDeviation="10" flood-color="#152344" flood-opacity=".32"/></filter></defs>';
 function key(i,x,y,r,t=keys[i]){
 if(!active(i))return;
 let stick=i===10||i===11;
 svg+='<g class="hot" tabindex="0" role="button" aria-label="'+keys[i]+'" data-k="'+i+'" transform="translate('+x+' '+y+')"><circle r="'+(r+2)+'" fill="#11141d"/><circle r="'+r+'" fill="url(#cap)" stroke="#595f6c"/>'+(stick?'<circle r="'+(r-5)+'" fill="#2c313f" stroke="#565c6c" stroke-width="2"/>':'<text text-anchor="middle" y="5" fill="white" font-family="Arial" font-weight="600" font-size="'+(r>13?15:11)+'">'+t+'</text>')+'<circle class="ring" r="'+(r+4)+'" fill="transparent"/></g>'
 }
 function joy(x,right){
 let side=right?1:-1,color=right?'#ff624e':'#23c9ff';
 svg+='<g transform="translate('+x+' 16)"><g filter="url(#shadow)" transform="scale('+side+' 1)"><path d="M-55 11 H-7 Q59 11 59 81 V278 Q59 344 -8 344 H-55 Z" fill="#151925"/><path d="M-56 17H-8Q57 17 57 79V274Q57 339 -8 339H-56Z" fill="url(#body)" stroke="#555c6e"/><rect x="-61" y="21" width="7" height="313" rx="3" fill="'+color+'"/></g>';
 key(right?6:22,24*side,13,13);
 key(right?7:23,-15*side,-5,14);
 key(right?4:21,-59*side,98,12,right?'SR':'SL');
 key(right?5:20,-59*side,238,12,right?'SL':'SR');
 let d=right?90:190;
 key(right?9:8,-32*side,39,9);key(right?10:11,0,right?190:97,33);
 (right?[1,3,2,0]:[17,18,16,19]).forEach((k,j)=>key(k,[0,31,0,-31][j],d+[-31,0,31,0][j],14));
 key(right?12:13,-16*side,256,13,right?'⌂':'◉');if(right)key(14,-16,300,12);
 svg+='</g>';
 }
 if(layout(c.mode)<3){if(layout(c.mode)!==0)joy(layout(c.mode)===2?147:250,false);if(layout(c.mode)!==1)joy(layout(c.mode)===2?353:250,true)}
 else{
 svg+='<path filter="url(#shadow)" d="M143 65Q95 54 69 125L24 291Q16 363 86 333L153 261Q250 246 347 261L414 333Q484 363 476 291L431 125Q405 54 357 65Z" fill="url(#body)" stroke="#505668"/>';
 key(22,91,70,16);key(6,409,70,16);
 key(25,95,260,16);key(24,405,260,16);
 key(11,121,140,34);key(10,303,214,34);[1,3,2,0].forEach((k,i)=>key(k,[377,411,377,343][i],[104,138,172,138][i],15));[17,18,16,19].forEach((k,i)=>key(k,[190,217,190,163][i],[179,206,233,206][i],12));key(8,190,103,11);key(9,307,103,11);key(12,275,134,12,'⌂');key(13,222,134,12,'◉');key(14,248,174,11);key(7,363,43,15);key(23,137,43,15);
 }
 $('drawing').innerHTML=svg+'</svg>';
 for(const g of document.querySelectorAll('.hot')){
   const i=+g.dataset.k;
   const stick=i===10||i===11;
   const title=document.createElementNS(g.namespaceURI,'title');
   title.textContent=(stick?stickNames[c.sticks[i===10?1:0]]+' / ':'')+buttonName(i)+tr(' ・ ')+assignment(i);
   g.setAttribute('aria-label',title.textContent);g.append(title);
   if(stick){
     const mark=document.createElementNS(g.namespaceURI,'text');
     mark.setAttribute('text-anchor','middle');mark.setAttribute('y','5');mark.setAttribute('fill','#edf4ff');
     mark.setAttribute('font-size','10');mark.textContent=[tr('移動'),tr('スクロール'),tr('無効')][c.sticks[i===10?1:0]];
     g.append(mark);
   }
   g.onclick=()=>editFromDiagram(i);
   g.onkeydown=e=>{if(['Enter',' '].includes(e.key)){e.preventDefault();g.onclick()}};
 }
}
function assignment(i){
 const op=bindings()[i];
 if(layer===3&&i===c.modifier)return tr('先に押すボタン');
 if(op?.macro)return tr('マクロ ・ ')+op.macro.length+tr(' 操作');
 return Array.isArray(op)?op[2]:actions[op];
}
function editFromDiagram(i){
 if(i===10||i===11){
   const side=i===10?1:0;select(i);
   $('stickTitle').textContent=side?tr('Rスティック'):tr('Lスティック');
   const choices=$('stickChoices');choices.replaceChildren();
   stickNames.forEach((name,index)=>{
     const choice=button(name,()=>{
       c.sticks[side]=index;draft();$('stickEditor').close();render();
     });
     choice.setAttribute('aria-pressed',String(c.sticks[side]===index));choices.append(choice);
   });
   $('editPress').textContent=tr('押し込み　・　')+assignment(i);
   $('editPress').onclick=()=>{$('stickEditor').close();pickButton(i)};
   $('stickEditor').showModal();return;
 }
 pickButton(i);
}
$('closeStick').onclick=()=>$('stickEditor').close();
function pickButton(i){
 select(i,true);
 const input=$('r'+i).querySelector('select');
 if(input.disabled){$('modifier').focus();return}
 try{input.showPicker?.()}catch{input.focus()}
}
function select(i,scroll=false){
 selected=i;
 document.querySelectorAll('[data-k]').forEach(e=>e.classList.toggle('selected',+e.dataset.k===i));
 $('current').textContent=keys[i]+'　→　'+assignment(i);
 if(scroll){
   const row=$('r'+i);
   row.scrollIntoView({block:'nearest'});
   row.querySelector('select').focus({preventScroll:true});
 }
}
function column(i){
 if(layout(c.mode)===0)return [7,9,0,4,5,10].includes(i)?'left':'right';
 if(layout(c.mode)===1)return [22,17,19,16,13,11].includes(i)?'left':'right';
 return [22,23,8,11,13,16,17,18,19,20,21,25].includes(i)?'left':'right';
}
function drawLines(){
 const svg=$('lines'),base=$('rows').getBoundingClientRect();
 svg.replaceChildren();
 if(!svg.clientWidth)return;
 for(const g of document.querySelectorAll('.hot')){
   const i=+g.dataset.k,row=$('r'+i);
   if(!row)continue;
   const left=column(i)==='left',sign=left?1:-1;
   const b=row.getBoundingClientRect(),k=g.querySelector('.ring').getBoundingClientRect();
   const x=(left?b.right:b.left)-base.left,y=b.top+b.height/2-base.top;
   const end=(left?k.left:k.right)-base.left,ey=k.top+k.height/2-base.top;
   const span=Math.abs(end-x)*.45;
   const path=document.createElementNS(svg.namespaceURI,'path');
   path.setAttribute('d',`M${x},${y} C${x+sign*span},${y} ${end-sign*span},${ey} ${end},${ey}`);
   path.dataset.k=i;
   path.classList.toggle('assigned',!!bindings()[i]);
   path.classList.toggle('selected',i===selected);
   path.classList.toggle('down',!!(lastKeys&(1<<i)));
   svg.append(path);
 }
}
const layoutObserver=new ResizeObserver(drawLines);
for(const id of ['rows','drawing','left','right'])layoutObserver.observe($(id));
$('rows').addEventListener('pointerover',e=>{
 const target=e.target.closest('[data-k]');
 document.querySelectorAll('[data-k]').forEach(el=>el.classList.toggle('hovered',el.dataset.k===target?.dataset.k));
});
$('rows').onpointerleave=()=>document.querySelectorAll('.hovered').forEach(el=>el.classList.remove('hovered'));
function render(){
 prepare();
 $('scope').replaceChildren(new Option(tr('共通の配置'),''));
 if(targetMode===c.mode)for(const [id,name] of Object.entries(targets))$('scope').add(new Option(name,id));
 if(c.scope&&![...$('scope').options].some(o=>o.value===c.scope))$('scope').add(new Option(c.scope,c.scope));
 $('scope').value=c.scope;
 $('scope').disabled=!secret||$('scope').options.length<2;
 $('scope').title=tr('Mac版でアプリ別の配置を追加し、Macから読み込んでください');
 [...$('layers').children].forEach((b,i)=>{
    b.setAttribute('aria-pressed',String(layer===i));
    b.onclick=()=>{layer=i;render()};
 });
 $('combo').hidden=layer!==3;
 $('modifier').replaceChildren(...order.filter(active).map(i=>new Option(keys[i],i)));
 $('modifier').value=c.modifier;
 $('modifier').onchange=()=>{c.modifier=+$('modifier').value;c.includeGestures=true;draft();render()};
 $('help').textContent=[tr('図のボタンをクリックして割り当てを変更'),tr('0.45秒押し続けると実行。短く押すと通常の操作。'),tr('離してから0.26秒以内にもう一度押すと実行。'),tr('先に押すボタンの通常操作も有効です。不要なら通常押しを「なし」に。')][layer];

 $('model').value=c.mode;
 if(!active(selected))selected=layout(c.mode)===1?18:3;
 diagram();$('left').replaceChildren();$('right').replaceChildren();$('roles').replaceChildren();
 const ordered=layout(c.mode)===0?[7,6,9,3,4,2,0,1,10,12,5,14]:order;
 ordered.filter(active).forEach(i=>{
 let r=document.createElement('div'),b=document.createElement('b'),s=document.createElement('select');
 r.dataset.k=i;r.id='r'+i;r.className='row';r.onclick=e=>{if(e.target===s)select(i);else pickButton(i)};s.onfocus=()=>select(i);b.textContent=keys[i];b.title=buttonName(i);s.setAttribute('aria-label',keys[i]+tr(' の操作'));options(s,actions);
 s.options[4].disabled=layer!==0;s.querySelector('option[value="32"]').disabled=layer!==0;s.disabled=layer===3&&i===c.modifier;
 const a=bindings()[i];
 s.add(new Option(a?.macro?tr('マクロを編集…'):tr('マクロを作成…'),27));
 if(a?.macro)s.add(new Option(tr('マクロ ・ ')+a.macro.length+tr(' 操作'),28));
 if(Array.isArray(a))s.add(new Option('⌨ '+a[2],26));
 s.value=a?.macro?28:Array.isArray(a)?26:a;
 const previous=s.value;
 s.onchange=()=>{
   const op=+s.value;s.value=previous;
   if(op===27)openMacro(i);
   else if(op===25){recording=i;openRecorder()}
   else if(op<25||op===29||op===30||op===31||op===32){if(layer)c.includeGestures=true;bindings()[i]=op;draft();render();select(i)}
 };
 if(s.disabled){s.add(new Option(tr('先に押す'),-1));s.value=-1}
 r.classList.toggle('assigned',!!a);
 r.append(b,s);$(column(i)).append(r);
 });
 c.sticks.forEach((v,i)=>{if(layout(c.mode)===i)return;let l=document.createElement('label'),s=document.createElement('select');options(s,stickNames);s.value=v;s.onchange=()=>{c.sticks[i]=+s.value;draft();render()};l.textContent=i?tr('Rスティック'):tr('Lスティック');l.append(s);$('roles').append(l)});
 for(let k of ['speed','wheel']){$(k).value=c[k];$(k[0]+'v').value=c[k];$(k).oninput=()=>{c[k]=+$(k).value;$(k[0]+'v').value=c[k];draft()}}
 $('reverse').checked=c.reverse;$('reverse').onchange=()=>{c.reverse=$('reverse').checked;draft()};
 select(selected);drawLines();highlight(lastKeys)
}

$('model').onchange=e=>{let m=+e.target.value;layer=0;selected=layout(m)===1?18:3;c=get('mode'+m)||defaults(m);draft();render()};
$('reset').onclick=()=>{if(confirm(tr('表示中の押し方だけ初期化しますか？'))){if(layer){c.includeGestures=true;const base=defaults(c.mode);c.gestures[layer-1]=base.gestures[layer-1];if(layer===3)c.modifier=base.modifier;}else c.buttons=defaults(c.mode).buttons;draft();render()}};
const codes={Space:49,Enter:36,Escape:53,Tab:48,Backspace:51,Delete:117,ArrowRight:124,ArrowLeft:123,ArrowDown:125,ArrowUp:126,PageDown:121,PageUp:116,Home:115,End:119,Slash:44,Comma:43,Period:47,Minus:27,Equal:24,BracketLeft:33,BracketRight:30,Semicolon:41,Quote:39,Backslash:42,Backquote:50};
'ASDFH GZXCV BQWERYT'.split('').forEach((k,i)=>{if(k!==' ')codes['Key'+k]=i});
Object.assign(codes,{KeyG:5,KeyZ:6,KeyX:7,KeyC:8,KeyV:9,KeyB:11,KeyQ:12,KeyW:13,KeyE:14,KeyR:15,KeyY:16,KeyT:17,KeyO:31,KeyU:32,KeyI:34,KeyP:35,KeyL:37,KeyJ:38,KeyK:40,KeyN:45,KeyM:46});
[29,18,19,20,21,23,22,26,28,25].forEach((v,i)=>codes['Digit'+i]=v);
$('abort').onclick=()=>$('record').close();
let steps=[],editingStep=null;
function openMacro(i){
 recording=i;
 const current=bindings()[i];
 steps=structuredClone(current?.macro||[]);
 $('macroTitle').textContent=keys[i]+tr(' ・ ')+$('layers').children[layer].textContent+tr(' のマクロ');
 drawSteps();
 $('macro').showModal();
}
function drawSteps(){
 const list=$('sequence');list.replaceChildren();
 $('count').textContent=steps.length+' / 16';
 $('addStep').disabled=$('addKey').disabled=steps.length>=16;
 $('saveMacro').disabled=!steps.length;
 if(!steps.length)list.textContent=tr('下のメニューから操作を追加してください。');
 steps.forEach(([op,delay],i)=>{
   const row=document.createElement('div');row.className='step';
   const n=document.createElement('b');n.textContent=i+1;
   const label=Array.isArray(op)?'⌨ '+op[2]:actions[op];
   const edit=button(label,()=>{editingStep=i;openRecorder()});
   edit.title=tr('ショートカットを記録して置き換える');
   const wait=document.createElement('input');wait.type='number';wait.min=0;wait.max=5000;wait.required=true;wait.value=delay;
   wait.setAttribute('aria-label',(i+1)+tr(' 番目の待ち時間（ミリ秒）'));
   wait.oninput=()=>{
     steps[i][1]=wait.valueAsNumber;
     $('saveMacro').disabled=steps.some(([,ms])=>!Number.isInteger(ms)||ms<0||ms>5000);
   };
   row.append(n,edit,wait);
   for(const [symbol,d,title] of [['↑',-1,tr('上へ')],['↓',1,tr('下へ')],['×',0,tr('削除')]]){
     const b=button(symbol,()=>{
       if(d)[steps[i],steps[i+d]]=[steps[i+d],steps[i]];
       else steps.splice(i,1);
       drawSteps();
     });
     b.setAttribute('aria-label',(i+1)+tr(' 番目を')+title);
     b.disabled=i+d<0||i+d>=steps.length;
     row.append(b);
   }
   list.append(row);
 });
}

function appendStep(action){
 if(steps.length>=16)return;
 steps.push([action,steps.length?100:0]);drawSteps();
 $('sequence').scrollTop=$('sequence').scrollHeight;
}
$('addStep').onclick=()=>appendStep(+$('stepType').value);
$('addKey').onclick=()=>{editingStep=null;openRecorder()};
$('discardMacro').onclick=()=>$('macro').close();
$('saveMacro').onclick=()=>{
 for(const input of $('sequence').querySelectorAll('input'))if(!input.reportValidity())return;
 if(!steps.length)return;
 if(layer)c.includeGestures=true;
 bindings()[recording]={macro:steps};
 $('macro').close();draft();render();select(recording,true);
};

const mods=[...$('keyMods').querySelectorAll('input')];
function chosenFlags(){return mods.reduce((bits,m)=>bits|(m.checked?+m.value:0),0)}
function symbols(f){
 return (f&262144?'⌃':'')+(f&524288?'⌥':'')+(f&131072?'⇧':'')+(f&1048576?'⌘':'');
}
let pending=null;
const eventFlags=e=>(e.metaKey<<20)|(e.altKey<<19)|(e.ctrlKey<<18)|(e.shiftKey<<17);
function previewKey(code='',physical=0){
 const flags=physical|chosenFlags(), label=code.replace(/^(Key|Digit)/,'');
 pending=code?[codes[code],flags,symbols(flags)+label]:null;
 const parts=[...symbols(flags)];
 if(label)parts.push(label);
 const preview=$('preview');preview.replaceChildren();
 for(const text of parts){
   const cap=document.createElement('kbd');cap.textContent=text;preview.append(cap);
 }
 if(!parts.length)preview.textContent=tr('キー入力待ち');
 $('confirmKey').disabled=!pending;
 $('keyHint').textContent=pending?tr('Return で登録 ・ 押し直して変更 ・ Esc で取消'):tr('キーを同時に押してください。Esc でキャンセル。');
}
function openRecorder(){
 for(const m of mods)m.checked=false;
 $('manual').open=false;
 previewKey();
 $('recordTitle').textContent=keys[recording]+tr(' のショートカット');
 $('record').showModal();
}
$('keyMods').onchange=()=>previewKey();
function finishKey(){
 if(!pending)return;
 const shortcut=pending;
 if($('macro').open){
   $('record').close();
   if(editingStep===null)appendStep(shortcut);
   else{steps[editingStep][0]=shortcut;drawSteps()}
   return;
 }
 if(layer)c.includeGestures=true;
 bindings()[recording]=shortcut;
 $('record').close();draft();render();select(recording,true);
}
$('useSpace').onclick=()=>previewKey('Space');
$('confirmKey').onclick=finishKey;
$('record').onkeydown=e=>{
 if(e.key==='Escape')return;
 e.preventDefault();
 if(e.repeat)return;
 const flags=eventFlags(e);
 if(e.code==='Enter'&&pending&&!flags)return finishKey();
 if(Object.hasOwn(codes,e.code))previewKey(e.code,flags);
 else if(['Control','Alt','Meta','Shift'].includes(e.key))previewKey('',flags);
 else{previewKey();$('keyHint').textContent=tr('このキーは未対応です。別のキーを入力してください。')}
};
$('record').onkeyup=e=>{if(!pending)previewKey('',eventFlags(e))};
window.addEventListener('blur',()=>{if($('record').open&&!pending)previewKey()});
function highlight(v){lastKeys=v;document.querySelectorAll('[data-k]').forEach(el=>el.classList.toggle('down',!!(v&(1<<+el.dataset.k))))}
function payload(){
 const {includeGestures,gestures,modifier,...config}=c;
 if(includeGestures)Object.assign(config,{gestures,modifier});
 return {op:includeGestures||c.scope||c.mode===6?'apply2':'apply',config};
}
function receive(state){

 const {targets:list,...config}=state;
 targets=list||{};targetMode=config.mode;
 c=config;c.includeGestures=!!c.gestures;prepare();draft();render();
 $('hint').textContent=tr('Macの設定を読み込みました');
}
async function call(op,token=secret,scope=''){
 let r=await fetch('http://127.0.0.1:49316/v4',{method:'POST',headers:{'Content-Type':'application/json','X-JoyGlide':token},body:JSON.stringify(op==='apply'?payload():{op,scope}),cache:'no-store',credentials:'omit',redirect:'error',signal:AbortSignal.timeout(op==='apply'?120000:3500)});
 if(!r.ok)throw Error(r.status);return r.json()
}
function connection(s){
 secret=s;if(!s){targets={};targetMode=-1;$('scope').disabled=true}else $('scope').disabled=$('scope').options.length<2;$('status').classList.toggle('on',!!s);$('status').textContent=s?tr('Mac 接続済み'):tr('Mac 未接続');$('connect').textContent=s?tr('接続を解除'):tr('Macと接続');
 if(!s){highlight(0);$('padstate').textContent=tr('プレビュー');$('telemetry').textContent=tr('点線は設定済みの操作です')}
}
function disconnect(){connection('');msg(tr('Macとの接続が切れました。再接続または設定のコピーをお試しください'))}
$('connect').onclick=()=>{
 if(!secret)return $('pair').showModal();
 call('disconnect').catch(()=>msg(tr('Macで新しいコードを発行すると古いコードは無効になります。')));
 connection('');
};
$('pair').onclose=()=>{$('token').value=''};
$('cancel').onclick=()=>$('pair').close();
$('pairForm').onsubmit=async e=>{
 e.preventDefault();let s=$('token').value.trim();$('token').value='';if(!/^[A-F0-9]{32}$/i.test(s)){$('why').textContent=tr('接続コードを確認してください。');return;}$('why').textContent=tr('接続を確認中…');
 try{
 let state=await call('read',s);connection(s);$('pair').close();$('token').value='';
 targets=state.targets||{};targetMode=state.mode;
 if(!get('draft')||confirm(tr('Macの共通配置を読み込みますか？ キャンセルで下書きを残します。')))receive(state);else render();
 msg(tr('Macに接続しました'));$('why').textContent=tr('アプリを再起動した場合は新しいコードを使用してください。')
 }catch{$('why').textContent=tr('接続できません。Macのアプリで再度コードをコピーし、Chromeのローカルネットワーク権限を確認してください。設定のコピーも使えます。')}
};
let applying=false;
$('apply').onclick=async()=>{
 if(!secret)return $('pair').showModal();
 if(applying)return;
 applying=true;$('apply').disabled=true;
 $('hint').textContent=tr('Mac側で設定の上書きを確認してください。');
 try{const result=await call('apply');targets=result.targets||{};targetMode=result.mode;render();$('hint').textContent=tr('Macに反映済み ・ ')+models[c.mode];msg(tr('Macに設定を反映しました'))}catch{$('hint').textContent=tr('適用の取消または通信エラー。Macから読み込んで状態を確認してください。')}
 finally{applying=false;$('apply').disabled=false}
};
async function readScope(scope){
 if(!secret)return $('pair').showModal();
 if(!confirm(tr('現在の下書きをMacの設定で置き換えますか？')))return;
 try{receive(await call('read',secret,scope))}catch{msg(tr('読み込めません。Macの機種と接続を確認してください。'))}
}
$('read').onclick=()=>readScope(c.scope||'');
$('scope').onchange=async e=>{const id=e.target.value;e.target.value=c.scope;await readScope(id)};
$('copy').onclick=async()=>{let data=JSON.stringify(payload());try{await navigator.clipboard.writeText(data);msg(tr('コピーしました。MacのJoyGlideで「コピーを取込」を押してください。'))}catch{$('payload').value=data;$('fallback').showModal();$('payload').select()}};
$('done').onclick=()=>$('fallback').close();
// Older Mac versions send localized battery labels with the live report.
function batteryLabel(label){
 if(!label)return '';
 return language==='en'
  ?label.replaceAll('左','Left').replaceAll('右','Right').replaceAll('約','~').replaceAll('5%以下','≤5%').replaceAll('・ 充電中（推定）','· Charging (est.)')
  :label.replaceAll('Left','左').replaceAll('Right','右').replaceAll('~','約').replaceAll('≤5%','5%以下').replaceAll('· Charging (est.)','・ 充電中（推定）');
}
function inputLabel(v){
 if(!v.connected)return tr('接続待ち');
 if(!v.keys)return v.info;
 return keys.filter((_,i)=>v.keys&(1<<i)).join(' + ');
}
async function poll(){
 if(secret&&!applying&&!document.hidden){const s=secret;try{let v=await call('live');if(secret===s){let same=v.mode===c.mode;highlight(same?v.keys:0);$('padstate').textContent=!same?tr('下書き'):batteryLabel(v.battery)|| (v.connected?tr('入力接続済み'):tr('接続待ち'));$('telemetry').textContent=!same?tr('Mac側の機種と異なります'):!v.trusted?tr('アクセシビリティの許可が必要です'):(v.paused?tr('一時停止中  '):'')+inputLabel(v)}}catch{if(secret===s&&!applying)disconnect()}}
 setTimeout(poll,secret?160:700)
}
function setLanguage(value){
 language=value;
 document.documentElement.lang=value;
 $('language').value=value;
 localStorage.setItem('jg.language',value);
 for(const update of translations)update();
 $('hint').textContent=tr('下書きはこのブラウザに保存されます');
 $('toast').hidden=true;
 localizeChoices();
 render();connection(secret);
}
$('language').onchange=e=>{
 setLanguage(e.target.value);
 if(requestedLanguage&&location.protocol==='https:')history.replaceState(null,'',location.pathname);
};
setLanguage(language);poll();
