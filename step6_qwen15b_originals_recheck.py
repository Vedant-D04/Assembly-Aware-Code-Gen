#!/usr/bin/env python3
"""Recheck frozen validation solutions against certified original examples."""
import argparse
import csv
import statistics
import subprocess
import sys
import tempfile
from collections import Counter
from pathlib import Path

import step5_qwen15b_analysis as analysis

sys.path.insert(0, str(Path(__file__).resolve().parent / 'originals_eval_tools'))
from grpo_reference_preflight import inputs, load, save, sha, SCORER_SHA
from grpo_diagnostic import compile_source
from original_example_suite import load_suite, verified_cases
from recheck_original_examples import check_examples, check_endl_cleanup

METHODS = ('standard', 'assembly_aware', 'iterative')


def summarize(rows, ids):
    by = {m: {r['problem_id']: r for r in rows if r['method'] == m} for m in METHODS}
    result = {'expected': len(ids)*len(METHODS), 'recorded': len(rows), 'methods': {}, 'comparisons': {}}
    for m, records in by.items():
        counts = Counter(r['status'] for r in records.values())
        ready = len(records)-counts['suite_needs_review']
        result['methods'][m] = {'statuses': dict(counts), 'certified_problems': ready,
            'passes': counts['sample_pass'], 'pass_rate_certified': counts['sample_pass']/ready if ready else None,
            'historical_passes': sum(r['historical_status']=='correct' for r in records.values()),
            'tokens': {k: sum(r['tokens'][k] for r in records.values()) for k in ('input_tokens','generated_tokens','model_calls','skipped_prompt_tokens')}}
    for m in METHODS[1:]:
        common = sorted(p for p in by['standard'].keys() & by[m].keys() if all(by[x][p]['status']=='sample_pass' for x in ('standard',m)))
        cleaned = [p for p in common if all(by[x][p].get('endl_cleanup',{}).get('status')=='sample_pass' for x in ('standard',m))]
        def stats(cohort, cleanup=False):
            values=[]
            for p in cohort:
                a,b=(by[x][p]['endl_cleanup'] if cleanup else by[x][p] for x in ('standard',m))
                values.append(100*(a['weighted_instruction_count']-b['weighted_instruction_count'])/a['weighted_instruction_count'])
            return {'ids':cohort,'count':len(cohort),'mean_percent':statistics.mean(values) if values else None,'median_percent':statistics.median(values) if values else None}
        result['comparisons'][m]={'raw':stats(common),'raw_on_cleanup_cohort':stats(cleaned),'cleanup':stats(cleaned,True)}
    result['common_passing_ids'] = sorted(p for p in ids if all(by[m].get(p,{}).get('status')=='sample_pass' for m in METHODS))
    return result


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--root',type=Path,default=Path('.'))
    p.add_argument('--example-suite',type=Path,required=True)
    p.add_argument('--output',type=Path,required=True)
    p.add_argument('--preflight',action='store_true')
    args=p.parse_args()
    root=args.root.resolve(); suite_path=args.example_suite.resolve(); output=args.output.resolve()
    dirs={m:root/'data/qwen15b_prompting'/m for m in METHODS[:2]}
    dirs['iterative']=root/'data/qwen15b_iterative'
    for path in [*dirs.values(),root/'data/dataset_audit_nyu',root/'Project_CodeNet',suite_path.parent]:
        if output==path or output in path.parents or path in output.parents:
            raise ValueError('Output overlaps inputs')
    if output.exists(): raise ValueError('Choose a new output directory')
    metas={m:load(d/'run_meta.json') for m,d in dirs.items()}
    ref=metas['standard']
    if not analysis.is_audited_experiment(ref) or ref['split']!='validation': raise ValueError('Expected audited validation')
    for m in METHODS: analysis.validate_metadata(m,metas[m],ref)
    analysis.verify_dataset(root,ref)
    experiments={m:analysis.load_prompting(m,dirs[m],metas[m]) for m in METHODS[:2]}
    experiments['iterative']=analysis.load_iterative(dirs['iterative'],metas['iterative'],experiments['standard'])
    analysis.validate_humans(experiments,root,ref)
    index,humans,_,meta,audit=inputs(root,1,42)
    ids=sorted(load(audit/'split_manifest.json')['validation']['problems'])
    for m in METHODS:
        if metas[m]['selected_problem_ids']!=ids or set(experiments[m]['records'])!=set(ids): raise ValueError(f'{m}: incomplete validation coverage')
    suite=load_suite(suite_path,audit)
    if sha(Path(__file__).resolve().parent/'originals_eval_tools/step1c_weighted_asm.py')!=SCORER_SHA: raise ValueError('Scorer hash mismatch')
    compiler=subprocess.check_output(['g++','--version'],text=True).splitlines()[0]
    target=subprocess.check_output(['g++','-dumpmachine'],text=True).strip()
    if sys.platform!='linux' or compiler!=meta['compiler']['version'] or target!=meta['compiler']['target']: raise ValueError('Use audited NYU Linux compiler')
    sources={}
    for m in METHODS:
        for pid in ids:
            record=experiments[m]['records'][pid]
            folder=dirs[m]/'problems'/pid
            if m=='iterative': folder=folder/'final'
            source=folder/'solution.cpp'
            if analysis.source_digest(source)!=record['source_sha256'] or record['result']['tests_total']!=1: raise ValueError(f'{m}/{pid}: artifact mismatch')
            sources[m,pid]=source
    cases={pid:verified_cases(suite_path.parent,suite['problems'][pid]) for pid in ids if suite['problems'][pid]['status']=='ready'}
    print(f'Preflight passed: {len(sources)} records; {len(cases)}/{len(ids)} certified suites',flush=True)
    if args.preflight: return
    output.mkdir(parents=True,exist_ok=False)
    save(output/'run_meta.json',{'protocol':'all_original_examples_v2','suite_sha256':sha(suite_path),'compiler':compiler,'target':target,'flags':meta['compiler']['flags'],'weights':meta['assembly']['weights'],'scorer_sha256':SCORER_SHA,'script_sha256':sha(Path(__file__)),'input_metadata_sha256':{m:sha(d/'run_meta.json') for m,d in dirs.items()},'selected_problem_ids':ids,'cleanup':True,'selection':'frozen historical solutions'})
    rows=[]
    for m in METHODS:
        for pid in ids:
            old=experiments[m]['records'][pid]; source=sources[m,pid]
            row={'method':m,'problem_id':pid,'historical_status':old['status'],'tokens':old['tokens'],'human':old['human'],'source_sha256':old['source_sha256'],'historical_result_sha256':old['result_sha256'],'status':'suite_needs_review'}
            if pid in cases:
                row['status']='missing_source'
                if source.is_file():
                    if sha(source)!=old['source_sha256']: raise ValueError('Source changed during run')
                    with tempfile.TemporaryDirectory(prefix='qwen-recheck-') as temp:
                        work=Path(temp)
                        binary,score=compile_source(source,work,'candidate',meta['assembly']['weights'])
                        row.update(score)
                        if binary is not None:
                            checks=check_examples(binary,cases[pid],suite_path.parent,work,index[pid])
                            passed=sum(c['status']=='sample_pass' for c in checks)
                            row.update(example_results=checks,tests_total=len(checks),tests_passed=passed,status='sample_pass' if passed==len(checks) else 'original_example_fail')
                            if row['status']=='sample_pass':
                                row['endl_cleanup']=check_endl_cleanup(source,score,cases[pid],suite_path.parent,work,index[pid],meta['assembly']['weights'])
            folder=output/'problems'/m/pid; folder.mkdir(parents=True)
            save(folder/'result.json',row); rows.append(row)
            save(output/'summary.json',summarize(rows,ids))
            print(f'[{len(rows)}/{len(ids)*3}] {m}/{pid}: {row["status"]}',flush=True)
    fields=['method','problem_id','historical_status','status','tests_total','tests_passed','weighted_instruction_count','cleanup_status','cleanup_weighted_count','input_tokens','generated_tokens','model_calls','skipped_prompt_tokens']
    with (output/'per_problem.csv').open('w',newline='') as f:
        writer=csv.DictWriter(f,fieldnames=fields,extrasaction='ignore'); writer.writeheader()
        for r in rows:
            cleanup=r.get('endl_cleanup',{})
            writer.writerow({**r,**r['tokens'],'cleanup_status':cleanup.get('status'),'cleanup_weighted_count':cleanup.get('weighted_instruction_count')})


if __name__=='__main__': main()
