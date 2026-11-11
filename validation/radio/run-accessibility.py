import os
import sys
import json
import shutil
import hashlib
import argparse
import subprocess
from pathlib import Path


parser = argparse.ArgumentParser()
parser.add_argument('--executable', type=Path, required=True)
parser.add_argument('--qt-bin', type=Path, required=True)
parser.add_argument('--imports', type=Path, required=True)
parser.add_argument('--output', type=Path, required=True)
arguments = parser.parse_args()
arguments.output.mkdir(parents=True, exist_ok=True)
binary_directory = arguments.output / 'bin'
binary_directory.mkdir(exist_ok=True)
input_hashes = {}
for name in ('executable', 'safety_executable'):
    original = getattr(arguments, name, None)
    if not original:
        continue
    frozen = (binary_directory / original.name).resolve()
    if original.resolve() != frozen:
        shutil.copy2(original, frozen)
    setattr(arguments, name, frozen)
    input_hashes[str(frozen)] = hashlib.sha256(frozen.read_bytes()).hexdigest()
environment = dict(os.environ, PATH=str(arguments.qt_bin) + os.pathsep + os.environ['PATH'], QT_SCALE_FACTOR='1')
results = []
cases = [('matrix', 178)] + [
    (kind + ':' + action + ':' + mode, 1)
    for kind in ('ERadio', 'ERadioButton')
    for action in ('Toggle', 'Press')
    for mode in ('delete', 'parent-delete', 'reenter')
] + [
    (kind + ':' + action + ':' + mode, 1)
    for kind in ('ERadio', 'ERadioButton')
    for action in ('Activation', 'StateChange')
    for mode in ('delete', 'reenter')
]
for name, expected in cases:
    destination = arguments.output / name.replace(':', '-')
    destination.mkdir(parents=True, exist_ok=True)
    path = destination / 'report.json'
    path.unlink(missing_ok=True)
    command = [str(arguments.executable), str(arguments.imports), str(path)]
    if name != 'matrix':
        command.append(name)
    timed_out = False
    try:
        process = subprocess.run(command, env=environment, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                                 timeout=30, creationflags=subprocess.CREATE_NO_WINDOW if os.name == 'nt' else 0)
        code, log = process.returncode, process.stdout
    except subprocess.TimeoutExpired as error:
        timed_out, code, log = True, None, error.stdout or b''
    (destination / 'process.log').write_bytes(log)
    report = json.loads(path.read_text()) if path.exists() else {}
    total = report.get('total', 0)
    failures = report.get('failures', expected)
    if code != 0 or total != expected or timed_out:
        failures = max(failures, 1)
    row = {'case': name, 'exitCode': code, 'timedOut': timed_out, 'total': expected,
           'reportedTotal': total, 'failures': failures, 'report': str(path)}
    results.append(row)
    print(name, code, total, failures, flush=True)
summary = {'total': sum(row['total'] for row in results), 'failures': sum(row['failures'] for row in results),
           'executable': str(arguments.executable), 'binarySha256': input_hashes, 'devicePixelRatio': 1,
           'executableSha256': hashlib.sha256(arguments.executable.read_bytes()).hexdigest(), 'results': results}
(arguments.output / 'summary.json').write_text(json.dumps(summary, indent=2))
raise SystemExit(bool(summary['failures']))
