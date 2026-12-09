"""Summarize actual target CSVs; no synthetic results. Usage: python compare.py baseline.csv resolved.csv"""
import csv,sys,statistics
for path in sys.argv[1:]:
    with open(path,newline='') as f: rows=list(csv.DictReader(f))
    if not rows: raise SystemExit('Empty CSV: '+path)
    r=[float(x['response_ms']) for x in rows];c=[float(x['control_cpu_ms']) for x in rows];miss=sum(int(x['deadline_miss']) for x in rows)
    print(f'{path}: N={len(rows)} misses={miss} ({miss/len(rows):.1%}) mean_R={statistics.mean(r):.3f} ms max_R={max(r):.3f} ms observed_max_control_CPU={max(c):.3f} ms')
