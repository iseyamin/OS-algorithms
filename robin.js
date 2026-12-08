
const prompt = require("prompt-sync")();
let n = +prompt("Processes: "), q = +prompt("Time Quantum: "), p = [];

for (let i = 0; i < n; i++)
    p.push({id:"P"+(i+1), at:+prompt("AT: "), bt:+prompt("BT: "), rem:0});

p.sort((a,b) => a.at-b.at);
p.forEach(x => x.rem = x.bt);

let t = 0, done = p.filter(x => !x.bt).length;
let i = 0, queue = [], gantt = [];

while (done < n) {
    while (i < n && p[i].at <= t) {
        if (p[i].rem > 0) queue.push(p[i]);
        i++;
    }

    if (!queue.length) {
        t = p[i].at;
        continue;
    }

    let x = queue.shift(), s = t;
    let run = Math.min(q, x.rem);
    t += run;
    x.rem -= run;
    gantt.push(`${x.id}(${s}-${t})`);

    while (i < n && p[i].at <= t) {
        if (p[i].rem > 0) queue.push(p[i]);
        i++;
    }

    if (x.rem) queue.push(x);
    else { x.ct = t; done++; }
}

let st = 0, sw = 0;
for (let x of p) {
    if (!x.bt) x.ct = x.at;
    x.tat = x.ct-x.at;
    x.wt = x.tat-x.bt;
    st += x.tat; sw += x.wt;
}

console.log(gantt.join(" | "));
console.table(p);
console.log("Avg TAT:",st/n,"Avg WT:",sw/n);
