import subprocess
import sys


prefixes = tuple("注意: 包含文件:".encode(encoding) for encoding in ("gbk", "utf-8"))
process = subprocess.Popen(sys.argv[1:], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
for line in process.stdout:
    for prefix in prefixes:
        if line.startswith(prefix):
            line = b"Note: including file:" + line[len(prefix):]
            break
    sys.stdout.buffer.write(line)
raise SystemExit(process.wait())
