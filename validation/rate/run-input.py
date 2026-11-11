import json
import os
import subprocess
import sys
from pathlib import Path

executable, imports, destination = map(Path, sys.argv[1:4])
destination.mkdir(parents=True, exist_ok=True)
backend_exit_codes = {}
for backend in ['reference', 'widgets']:
    folder = destination / backend
    (folder / 'report.json').unlink(missing_ok=True)
    with open(destination / (backend + '.log'), 'w', encoding='utf-8') as output:
        result = subprocess.run([str(executable), str(imports), str(folder), backend],
                                env=os.environ, stdout=output, stderr=subprocess.STDOUT, timeout=180,
                                creationflags=subprocess.CREATE_NO_WINDOW if os.name == "nt" else 0)
    backend_exit_codes[backend] = result.returncode
    (destination / 'backend-exit-codes.json').write_text(json.dumps(backend_exit_codes, indent=2), encoding='utf-8')
    if result.returncode:
        raise SystemExit(1)

reference = json.loads((destination / 'reference/report.json').read_text(encoding='utf-8'))
widgets = json.loads((destination / 'widgets/report.json').read_text(encoding='utf-8'))
samples = []
for expected, actual in zip(reference['samples'], widgets['samples'], strict=True):
    assert expected['case'] == actual['case']
    samples.append({'case': expected['case'], 'reference': expected['reference'], 'widgets': actual['widgets'],
                    'matched': expected['reference'] == actual['widgets']})
failures = sum(not row['matched'] for row in samples)
(destination / 'report.json').write_text(json.dumps({'total': len(samples), 'failures': failures,
                                                   'backendExitCodes': backend_exit_codes, 'samples': samples},
                                                  ensure_ascii=False, indent=2) + '\n', encoding='utf-8')
print(f'{failures}/{len(samples)} differ', flush=True)
raise SystemExit(bool(failures))
