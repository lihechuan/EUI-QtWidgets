import argparse
import hashlib
import json
import os
import subprocess
import sys
from pathlib import Path


parser = argparse.ArgumentParser()
parser.add_argument('--executable', type=Path, required=True)
parser.add_argument('--qt-bin', type=Path, required=True)
parser.add_argument('--imports', type=Path, required=True)
parser.add_argument('--output', type=Path, required=True)
parser.add_argument('--safety-executable', type=Path)
arguments = parser.parse_args()
arguments.output.mkdir(parents=True, exist_ok=True)
environment = os.environ.copy()
environment['PATH'] = str(arguments.qt_bin) + os.pathsep + environment['PATH']
environment.pop('CHECK_BOX_CASES', None)
results = []
safety_cases = (
    'check-value-delete', 'check-click-delete', 'check-value-reenter',
    'button-value-delete', 'button-click-delete', 'button-value-reenter',
    'factory-delete', 'factory-delete-throw', 'factory-throw', 'factory-failed-delete',
    'factory-replace-model', 'factory-replace-factory', 'factory-invalid-ancestor',
    'group-value-delete', 'group-value-reenter', 'group-changed-delete',
    'option-destroy-delete', 'option-destroy-reenter', 'option-external-delete',
    'check-next-delete', 'check-next-delete-throw', 'check-next-throw', 'check-next-failed-delete',
    'check-next-replace', 'check-next-reenter', 'check-state-delete', 'check-checked-delete',
    'button-next-delete', 'button-next-delete-throw', 'button-next-throw', 'button-next-failed-delete',
    'button-next-replace', 'button-next-reenter', 'button-state-delete', 'button-checked-delete',
    'group-child-value-delete', 'group-child-state-delete', 'group-child-value-reenter',
    'group-rejected-delete', 'group-click-delete', 'group-click-rebuild',
    'check-window-delete', 'button-window-delete', 'group-window-delete',
)
for scale in ('1', '1.25', '1.5', '2'):
    environment['QT_SCALE_FACTOR'] = scale
    folder = arguments.output / ('dpr' + scale)
    for mode in ('behavior', 'appearance', 'animation'):
        target = folder / mode
        target.mkdir(parents=True, exist_ok=True)
        report_path = target / 'report.json'
        report_path.unlink(missing_ok=True)
        command = ([sys.executable, str(Path(__file__).with_name('compare.py')),
                    str(arguments.executable), str(arguments.imports), str(target)] if mode == 'behavior' else
                   [str(arguments.executable), str(arguments.imports), str(target), mode])
        result = subprocess.run(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, env=environment)
        (folder / (mode + '.log')).write_bytes(result.stdout)
        report = json.loads(report_path.read_text()) if report_path.exists() else {}
        row = {'dpr': scale, 'suite': mode, 'exitCode': result.returncode, 'report': str(report_path),
               'total': report.get('total', 0), 'failures': report.get('failures', 1),
               'backendExitCodes': report.get('backendExitCodes', {}),
               'failedCases': [sample for sample in report.get('samples', []) if not sample['matched']]}
        results.append(row)
        print(f"DPR {scale} {mode}: {row['failures']}/{row['total']} failed", flush=True)
    if arguments.safety_executable:
        for case in safety_cases:
            target = folder / 'safety' / case
            target.mkdir(parents=True, exist_ok=True)
            report_path = target / 'report.json'
            report_path.unlink(missing_ok=True)
            timed_out = False
            try:
                result = subprocess.run([str(arguments.safety_executable), str(target), case],
                                        stdout=subprocess.PIPE, stderr=subprocess.STDOUT, env=environment, timeout=15)
                exit_code, log = result.returncode, result.stdout
            except subprocess.TimeoutExpired as error:
                timed_out = True
                exit_code, log = None, error.stdout or b''
            (target / 'process.log').write_bytes(log)
            report = json.loads(report_path.read_text()) if report_path.exists() else {}
            row = {'dpr': scale, 'suite': 'safety/' + case, 'exitCode': exit_code, 'timedOut': timed_out,
                   'report': str(report_path), 'total': report.get('total', 0), 'failures': report.get('failures', 1)}
            results.append(row)
            print(f"DPR {scale} safety/{case}: {row['failures']}/{row['total']} failed", flush=True)
reference = arguments.imports / 'EUI/controls/form'
summary = {'total': sum(row['total'] for row in results), 'failures': sum(row['failures'] for row in results),
           'executable': str(arguments.executable), 'results': results,
           'referenceSha256': {name: hashlib.sha256((reference / (name + '.qml')).read_bytes()).hexdigest()
                               for name in ('ECheckBox', 'ECheckBoxButton', 'ECheckBoxGroup')}}
(arguments.output / 'summary.json').write_text(json.dumps(summary, indent=2))
raise SystemExit(bool(summary['failures']))
