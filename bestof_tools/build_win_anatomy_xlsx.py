import re, json, sys
sys.path.insert(0,'/tmp/anat/build')
from tags import T as T_OLD, LEGEND
exec(open('/tmp/anat/new/tags_new.py').read())
T = {**T_OLD, **T}
LEGEND = LEGEND[:-2] + [("ASM","Inline x86 assembly in the C++ source: lower static count, but the program no longer compiles for ARM (exploits the x86-only metric).")] + LEGEND[-2:]
from openpyxl import Workbook
from openpyxl.styles import Font, PatternFill, Alignment
from openpyxl.utils import get_column_letter as L
sec = {"## DPO rewrite":"dpo-typical","## DPO from scratch":"dpo-scratch","## Base from scratch":"scratch-base","## Base rewrite":"val-typical-base"}
notes, cur = {}, None
for line in open('/mnt/project-files/dpo/win_notes.md'):
    for k,v in sec.items():
        if line.startswith(k): cur=v
    m = re.match(r"- (p\d+) \d+->\d+: (.*)", line.strip())
    if m and cur: notes[(cur,m[1])] = m[2]
per = {**json.load(open('/tmp/anat/perwin.json')), **json.load(open('/tmp/anat/perwin_new.json'))}
for run,d in NOTES.items():
    for pid,txt in d.items():
        if pid!='style': notes[(run,pid)] = txt
LABEL = {"scratch-base":("Untrained, plain prompt","From scratch"),"generic-base":("Untrained, generic prompt","From scratch"),
"efficient-base":("Untrained, lean prompt","From scratch"),"dpo-scratch":("DPO (rewrite-trained)","From scratch"),
"scratch-scratchdpo":("DPO (statement-trained)","From scratch"),"dpo-safe-scratch":("Safer DPO","From scratch"),
"grpo-scratch":("GRPO","From scratch"),"val-typical-base":("Untrained","Rewrite"),"dpo-typical":("DPO","Rewrite"),
"dpo-safe-typical":("Safer DPO","Rewrite"),"grpo-typical":("GRPO","Rewrite")}
ORDER = ["scratch-base","generic-base","efficient-base","dpo-scratch","scratch-scratchdpo","dpo-safe-scratch","grpo-scratch","val-typical-base","dpo-typical","dpo-safe-typical","grpo-typical"]
SETUPS = ["gcc-O3","gcc-O2","gcc-Os","clang-O3","clang-O2","arm64-gcc-O3","arm64-clang-O3"]
tags = [t for t,_ in LEGEND]
F = Font(name="Arial", size=10); B = Font(name="Arial", size=10, bold=True, color="FFFFFF")
HF = PatternFill("solid", fgColor="1F3864"); FLAG = PatternFill("solid", fgColor="FCE4D6")
wb = Workbook(); ws = wb.active; ws.title = "Wins"
head = ["Run","Model","Task","Problem","Seed weighted count","Model weighted count","Cut vs seed","Tags","Note"] + \
       [f"Cut % {s}" for s in SETUPS] + ["Kept on all 7 setups"] + tags
ws.append(head)
r = 1
for run in ORDER:
    for pid in sorted(T[run]):
        r += 1
        p = per[f"{run}/{pid}"]
        row = [run, *LABEL[run], pid, p["seed_count"], p["model_count"], f"=(E{r}-F{r})/E{r}", T[run][pid], notes.get((run,pid),"")]
        row += [p[s] for s in SETUPS]
        c0, c1 = L(10), L(16)
        row += [f'=IF(COUNTIF({c0}{r}:{c1}{r},">0")=7,"yes","no")']
        tl = T[run][pid].split(",")
        row += [1 if t in tl else 0 for t in tags]
        ws.append(row)
        if any(t in tl for t in ("HAZARD","ALGO-","UNROLL","FP","ASM")):
            for c in range(1,10): ws.cell(r,c).fill = FLAG
N = r
for row in ws.iter_rows():
    for c in row: c.font = F
for c in ws[1]: c.font = B; c.fill = HF; c.alignment = Alignment(wrap_text=True, vertical="center")
for i in range(2,N+1):
    ws.cell(i,7).number_format = "0.0%"
    ws.cell(i,9).alignment = Alignment(wrap_text=True, vertical="top")
    for c in range(10,17): ws.cell(i,c).number_format = "0.0"
widths = {1:18,2:22,3:12,4:9,5:10,6:10,7:9,8:22,9:70}
for c,w in widths.items(): ws.column_dimensions[L(c)].width = w
for c in range(10,len(head)+1): ws.column_dimensions[L(c)].width = 9
ws.freeze_panes = "E2"; ws.auto_filter.ref = f"A1:{L(len(head))}{N}"
ws.row_dimensions[1].height = 42
# Patterns sheet
ps = wb.create_sheet("Patterns")
ps.append(["Share of wins showing each pattern (formulas over the Wins sheet)"])
ps.append(["Pattern","Meaning"] + [" ".join(LABEL[x]) for x in ORDER])
ps.append(["Wins analysed",""] + [f'=COUNTIF(Wins!$A$2:$A${N},"{x}")' for x in ORDER])
for i,(t,desc) in enumerate(LEGEND):
    col = L(len(head)-len(tags)+1+i)
    rr = ps.max_row + 1
    ps.append([t, desc] + [f'=SUMIFS(Wins!${col}$2:${col}${N},Wins!$A$2:$A${N},"{x}")/{L(3+j)}$3' for j,x in enumerate(ORDER)])
    for j in range(len(ORDER)): ps.cell(rr,3+j).number_format = "0%"
rr = ps.max_row + 2
ps.cell(rr,1,"Median cut vs seed (x86 GCC -O3, training compiler)")
start=2
for j,x in enumerate(ORDER):
    end=start+len(T[x])-1
    ps.cell(rr,3+j,f'=MEDIAN(Wins!$G${start}:$G${end})').number_format="0.0%"
    start=end+1
ps.cell(rr+1,1,"Wins kept on all 7 compiler setups")
for j,x in enumerate(ORDER):
    ps.cell(rr+1,3+j,f'=COUNTIFS(Wins!$A$2:$A${N},"{x}",Wins!$Q$2:$Q${N},"yes")/{L(3+j)}$3').number_format="0%"
ps.cell(rr+3,1,"Static only: counts come from compiling, nothing was executed off x86. Setups: GCC 13.3 (-O3/-O2/-Os), Clang 18.1 (-O3/-O2), aarch64 GCC 13.3 and Clang 18.1 at -O3. The seed is the typical human solution for that problem.")
for row in ps.iter_rows():
    for c in row: c.font = F
ps["A1"].font = Font(name="Arial", size=11, bold=True)
for c in ps[2]: c.font = B; c.fill = HF
ps.column_dimensions["A"].width = 30; ps.column_dimensions["B"].width = 80
for c in "CDEFGHIJKLM": ps.column_dimensions[c].width = 14
for c in ps[2]: c.alignment = Alignment(wrap_text=True, vertical="center")
ps.row_dimensions[2].height = 45
for i in range(4, 4+len(LEGEND)): ps.cell(i,2).alignment = Alignment(wrap_text=True)
wb.move_sheet("Patterns", -1)
wb.save('/mnt/project-files/dpo/win_anatomy_all_runs.xlsx')
print(N-1)
