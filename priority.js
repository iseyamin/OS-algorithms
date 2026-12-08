
const prompt = require("prompt-sync")();
let n = +prompt("Processes: "), p = [];

for (let i = 0; i < n; i++)
    p.push({id:"P"+(i+1), at:+prompt("AT: "), bt:+prompt("BT: "), pr:+prompt("Priority: "), rem:0});

p.forEach(x => x.rem=x.bt);
let t=0, c=p.filter(x=>!x.bt).length, g=[];

while (c<n) {
    let r=p.filter(x=>x.at<=t && x.rem>0)
           .sort((a,b)=>a.pr-b.pr || a.at-b.at);

    if (!r.length) { t++; continue; }

    let x=r[0], s=t;
    t++; x.rem--;

    let last=g[g.length-1];
    if (last && last.id===x.id) last.end=t;
    else g.push({id:x.id,start:s,end:t});

    if (!x.rem) { x.ct=t; c++; }
}

let st=0, sw=0;
for (let x of p) {
    if (!x.bt) x.ct=x.at;
    x.tat=x.ct-x.at;
    x.wt=x.tat-x.bt;
    st+=x.tat; sw+=x.wt;
}

console.log(g.map(x=>`${x.id}(${x.start}-${x.end})`).join(" | "));
console.table(p);
console.log("Avg TAT:",st/n,"Avg WT:",sw/n);
