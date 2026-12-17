const fs=require('fs'),assert=require('assert'),location={hash:''},window={};
function element(){return {value:'',append(){},replaceChildren(...args){this.n=args.length},scrollIntoView(){}}}
const nodes={},document={getElementById:id=>nodes[id]??=element(),createElement:()=>element(),querySelector:()=>element()};
eval(fs.readFileSync('viewers/code.html','utf8').split('<script>')[1].split('</script>')[0]+`
assert.equal(el('list').n,905);
for(const [g,n] of [['warn',82],['reg',35],['path',3],['float',10]]){el('group').value=g;filter();console.log(g,el('list').n);assert.equal(el('list').n,n)}
el('group').value='';el('q').value='FUN_0801cf44';filter();assert.equal(el('list').n,1);
for(const q of ['0x801cf44','FUN_0x0801cf44','0801cf44']){el('q').value=q;filter();assert.equal(el('list').n,1)}
el('q').value='';
for(const a of keys){location.hash='#'+a;show();assert(el('code').textContent.length>10);assert(db[a][7].includes(a))}
console.log('905/905')
`)
