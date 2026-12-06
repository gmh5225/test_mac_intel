from pathlib import Path
import json
import subprocess as sp
import sys
import time

r = Path(__file__).resolve().parent
run_id, = sys.argv[1:]
endpoint = 'repos/gmh5225/test_mac_intel/actions/'
last = None
def api(path):
    failures = 0
    while True:
        response = sp.run(['gh', 'api', endpoint + path], capture_output=True, text=True)
        if response.returncode == 0:
            return json.loads(response.stdout)
        if 'rate limit exceeded' in response.stderr.lower():
            limits = sp.run(['gh', 'api', 'rate_limit'], capture_output=True, text=True)
            reset = json.loads(limits.stdout)['resources']['core']['reset'] if limits.returncode == 0 else time.time()+60
            while time.time() < reset+2:
                time.sleep(min(55, reset+2-time.time()))
            continue
        failures += 1
        if failures == 3:
            raise RuntimeError(response.stderr)
        time.sleep(10)

while True:
    run = api('runs/' + run_id)
    receipt = {key: run[key] for key in ('id', 'head_sha', 'status', 'conclusion', 'html_url', 'run_attempt')}
    (r / 'native-run.json').write_text(json.dumps(receipt, indent=2) + '\n')
    artifacts = api('runs/' + run_id + '/artifacts')['artifacts']
    missing = []
    for item in artifacts:
        dest = r / 'native' / item['name']
        expected = {key: item[key] for key in ('id', 'name', 'digest', 'size_in_bytes')}
        if not (dest / 'download.json').exists() or json.loads((dest / 'download.json').read_text()) != expected:
            missing.append(item['name'] + '=' + str(dest))
    if missing:
        for attempt in range(4):
            result=sp.run([sys.executable, next(parent / 'round361-shared-x86-guarded-arm-ppc/evidence.py' for parent in r.parents if (parent / 'round361-shared-x86-guarded-arm-ppc/evidence.py').is_file()), run_id, *missing])
            if result.returncode==0:break
            if attempt==3:result.check_returncode()
            time.sleep(5*(attempt+1))
    state = (run['status'], run['conclusion'], len(artifacts))
    if state != last:
        print(state, flush=True)
        last = state
    if run['status'] == 'completed':
        assert run['conclusion'] == 'success', receipt
        sp.run([sys.executable, r / 'review-native.py'], check=True)
        break
    time.sleep(55)
