import os
import sys
import json
import subprocess
from pathlib import Path


executable, imports, destination = map(Path, sys.argv[1:4])
destination.mkdir(parents=True, exist_ok=True)
backend_exit_codes = {}
for backend in ('reference', 'widgets'):
    folder = destination / backend
    (folder / 'report.json').unlink(missing_ok=True)
    result = subprocess.run([str(executable), str(imports), str(folder), 'behavior-' + backend],
                            stdout=subprocess.PIPE, stderr=subprocess.STDOUT, env=os.environ,
                            creationflags=subprocess.CREATE_NO_WINDOW if os.name == 'nt' else 0)
    (destination / (backend + '.log')).write_bytes(result.stdout)
    backend_exit_codes[backend] = result.returncode
    (destination / 'backend-exit-codes.json').write_text(json.dumps(backend_exit_codes, indent=2))
    if result.returncode:
        (destination / 'report.json').write_text(json.dumps({
            'total': 0, 'failures': 1, 'samples': [], 'backendExitCodes': backend_exit_codes,
        }, indent=2))
        raise SystemExit(1)

reference = json.loads((destination / 'reference/report.json').read_text())
widgets = json.loads((destination / 'widgets/report.json').read_text())
samples = []
for expected, actual in zip(reference['samples'], widgets['samples'], strict=True):
    assert expected['case'] == actual['case']
    samples.append({'case': expected['case'], 'matched': expected['reference'] == actual['widgets'],
                    'reference': expected['reference'], 'widgets': actual['widgets']})
failures = sum(not row['matched'] for row in samples)
(destination / 'report.json').write_text(json.dumps({
    'total': len(samples), 'failures': failures, 'samples': samples, 'backendExitCodes': backend_exit_codes,
}, indent=2))
print(f'{failures}/{len(samples)} failed')
raise SystemExit(bool(failures))
