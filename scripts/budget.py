import argparse
import json
from pathlib import Path
import numpy as np
from film import read_job
from sections import BLOCK, COUNT, frame_timings, measured_review, record

def probes(review):
    observed=frame_timings(review/"render.log")
    for first in range(0,COUNT,BLOCK):
        order=sorted(range(first,first+BLOCK),key=lambda n:observed[n][0])
        yield order[len(order)//2],order[int(len(order)*.95)]

def budget(review,study):
    screen=measured_review(review)
    sample_spec=read_job(study)
    if sample_spec["width"]!=3840 or sample_spec.get("samples",0)<1:raise ValueError("Expected native 4K probes")
    review_spec=json.loads((review/"spec.json").read_bytes())
    observed=frame_timings(review/"render.log")
    sampled=frame_timings(study/"render.log")
    if any(t<=0 or not np.isfinite(t) or m<=0 for t,m in sampled.values()):
        raise ValueError("Invalid probe time or memory")
    if max(m for _,m in sampled.values())>=24*1024:raise ValueError("Probe exceeded the 24 GiB device budget")
    estimates=[]
    high=[]
    for i,(typical,expensive) in enumerate(probes(review)):
        if typical not in sampled or expensive not in sampled:
            raise ValueError(f"Missing UHD probe pair {typical}, {expensive}")
        ratios=[sampled[n][0]/observed[n][0] for n in (typical,expensive)]
        cost=sum(observed[n][0] for n in range(i*BLOCK,(i+1)*BLOCK))
        estimates.append(cost*sum(ratios)/2)
        high.append(max(cost*max(ratios),sampled[expensive][0]*BLOCK))
    return dict(review=screen,review_spec=review_spec,study=sample_spec,peak_probe_mib=max(m for _,m in sampled.values()),
                estimated_gpu_hours=sum(estimates)/3600,stress_gpu_hours=sum(high)/3600,
                seconds_by_section=estimates,
                scope="GPU and frame queue only. Add grade, encode, QC and offline time, "
                      "and reserve time for rerenders before the delivery.")

if __name__=="__main__":
    parser=argparse.ArgumentParser()
    parser.add_argument("review",type=Path)
    parser.add_argument("--study",type=Path)
    args=parser.parse_args()
    print(measured_review(args.review))
    if args.study:
        result=budget(args.review,args.study)
        print(json.dumps(result,indent=2))
        record(args.study/"budget.json",result)
    else:
        print(" ".join(str(n) for pair in probes(args.review) for n in pair))
