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
parser.add_argument('--safety-executable', type=Path)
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
environment = os.environ.copy()
environment['PATH'] = str(arguments.qt_bin) + os.pathsep + environment['PATH']
environment.pop('RADIO_CASES', None)
results = []
safety_cases = (
    'radio-model-delete', 'radio-checked-delete', 'radio-changed-delete', 'radio-model-reenter',
    'radio-changed-reenter', 'radio-window-delete', 'button-model-delete', 'button-checked-delete',
    'button-changed-delete', 'button-model-reenter', 'button-changed-reenter', 'button-window-delete',
    'factory-delete', 'factory-delete-throw', 'factory-throw', 'factory-failed-delete',
    'factory-replace-model', 'factory-replace-factory', 'factory-invalid-ancestor',
    'group-value-delete', 'group-value-reenter', 'group-changed-delete', 'option-destroy-delete',
    'option-destroy-reenter', 'option-external-delete', 'group-click-rebuild', 'group-window-delete',
    'radio-value-delete', 'radio-value-reenter', 'button-value-delete', 'button-value-reenter',
    'radio-peer-delete', 'button-peer-delete', 'radio-native-group', 'button-native-group',
    'radio-native-group-multiple', 'button-native-group-multiple',
    'radio-label-event-delete', 'radio-effect-delete',
    'radio-checkable-delete', 'radio-checkable-reenter', 'radio-checkable-forced-delete', 'radio-checkable-checked-reenter',
    'button-checkable-delete', 'button-checkable-reenter', 'button-checkable-forced-delete', 'button-checkable-checked-reenter',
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
        result = subprocess.run(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, env=environment,
                                creationflags=subprocess.CREATE_NO_WINDOW if os.name == 'nt' else 0)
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
                                        stdout=subprocess.PIPE, stderr=subprocess.STDOUT, env=environment, timeout=15,
                                        creationflags=subprocess.CREATE_NO_WINDOW if os.name == 'nt' else 0)
                exit_code, log = result.returncode, result.stdout
            except subprocess.TimeoutExpired as error:
                timed_out = True
                exit_code, log = None, error.stdout or b''
            (target / 'process.log').write_bytes(log)
            report = json.loads(report_path.read_text()) if report_path.exists() else {}
            row = {'dpr': scale, 'suite': 'safety/' + case, 'exitCode': exit_code, 'timedOut': timed_out,
                   'report': str(report_path), 'total': 1, 'reportedTotal': report.get('total', 0),
                   'failures': max(report.get('failures', 1), int(exit_code != 0 or timed_out))}
            results.append(row)
            print(f"DPR {scale} safety/{case}: {row['failures']}/{row['total']} failed", flush=True)
reference = arguments.imports / 'EUI/controls/form'
summary = {'total': sum(row['total'] for row in results), 'failures': sum(row['failures'] for row in results),
           'executable': str(arguments.executable), 'binarySha256': input_hashes, 'results': results,
           'referenceSha256': {name: hashlib.sha256((reference / (name + '.qml')).read_bytes()).hexdigest()
                               for name in ('ERadio', 'ERadioButton', 'ERadioGroup')}}
(arguments.output / 'summary.json').write_text(json.dumps(summary, indent=2))
raise SystemExit(bool(summary['failures']))
