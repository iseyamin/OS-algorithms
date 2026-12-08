
const prompt = require("prompt-sync")();
let n = +prompt("Processes: "), p = [];

for (let i = 0; i < n; i++)
    p.push({id:"P"+(i+1), at:+prompt("AT: "), bt:+prompt("BT: "), pr:+prompt("Priority: "), done:false});

let t = 0, c = 0, gantt = [];

while (c < n) {
    let r = p.filter(x => !x.done && x.at <= t)
             .sort((a,b) => a.pr-b.pr || a.at-b.at);

    if (!r.length) { t++; continue; }

    let x = r[0], s = Math.max(t,x.at);
    t = s + x.bt;
    x.ct = t;
    x.done = true;
    c++;
    gantt.push(`${x.id}(${s}-${t})`);
}

let st=0, sw=0;
for (let x of p) {
    x.tat=x.ct-x.at;
    x.wt=x.tat-x.bt;
    st+=x.tat; sw+=x.wt;
}

console.log(gantt.join(" | "));
console.table(p);
console.log("Avg TAT:",st/n,"Avg WT:",sw/n);
