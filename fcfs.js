
const prompt = require("prompt-sync")();
let n = +prompt("Number of processes: "), p = [];

for (let i = 0; i < n; i++)
    p.push({id: "P"+(i+1), at: +prompt("AT: "), bt: +prompt("BT: ")});

p.sort((a,b) => a.at-b.at);
let t = 0, gantt = [], sumT = 0, sumW = 0;

for (let x of p) {
    t = Math.max(t, x.at);
    let s = t;
    t += x.bt;
    x.ct = t;
    x.tat = t-x.at;
    x.wt = x.tat-x.bt;
    sumT += x.tat;
    sumW += x.wt;
    if (x.bt > 0) gantt.push(`${x.id}(${s}-${t})`);
}

console.log(gantt.join(" | "));
console.table(p);
console.log("Avg TAT:", sumT/n, "Avg WT:", sumW/n);
