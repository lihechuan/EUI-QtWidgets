import os
import sys
import json
import time
import zlib
import struct
import threading
import subprocess
import http.server
from pathlib import Path

executable, imports, destination = sys.argv[1:]
output = Path(destination)
output.mkdir(parents=True, exist_ok=True)

def chunk(kind, body):
    return struct.pack(">I", len(body)) + kind + body + struct.pack(">I", zlib.crc32(kind + body))

pixels = b"".join(b"\0" + b"".join(bytes((x % 256, y % 256, 180, 200))
                                  for x in range(150)) for y in range(90))
png = (b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", 150, 90, 8, 6, 0, 0, 0))
       + chunk(b"IDAT", zlib.compress(pixels)) + chunk(b"IEND", b""))

class Handler(http.server.BaseHTTPRequestHandler):
    def log_message(self, *args):
        pass

    def do_GET(self):
        if self.path.startswith("/slow"):
            time.sleep(0.16)
        error = self.path.startswith("/error")
        redirect = self.path.startswith("/redirect")
        self.send_response(404 if error else 302 if redirect else 200)
        if redirect:
            self.send_header("Location", "/image.png")
        body = b"" if error or redirect else png
        self.send_header("Content-Type", "image/png")
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        try:
            self.wfile.write(body)
        except (BrokenPipeError, ConnectionResetError, ConnectionAbortedError):
            pass

server = http.server.ThreadingHTTPServer(("127.0.0.1", 0), Handler)
threading.Thread(target=server.serve_forever, daemon=True).start()
results = []
try:
    for kind, path in [("http", "image"), ("redirect", "redirect"), ("slow", "slow"),
                       ("http-error", "error"), ("cancel", "slow")]:
        environment = os.environ.copy()
        environment["EUI_AVATAR_IMAGE_KIND"] = kind
        environment["EUI_AVATAR_SOURCE"] = f"http://127.0.0.1:{server.server_port}/{path}.png"
        if kind == "cancel":
            environment["EUI_AVATAR_CANCEL"] = "1"
        with (output / (kind + ".log")).open("w", encoding="utf-8") as log:
            result = subprocess.run([executable, imports, str(output / kind), "-image"],
                                    env=environment, stdout=log, stderr=subprocess.STDOUT)
        report = output / kind / "report.json"
        samples = json.loads(report.read_text(encoding="utf-8")) if report.exists() else []
        results.append({"case": kind, "exitCode": result.returncode,
                        "passed": sum(sample["matched"] for sample in samples),
                        "total": len(samples)})
finally:
    server.shutdown()
    server.server_close()
(output / "report.json").write_text(json.dumps(results, indent=2), encoding="utf-8")
print("Avatar network:", sum(item["passed"] for item in results), "/",
      sum(item["total"] for item in results), "checks passed")
sys.exit(any(item["exitCode"] != 0 or item["total"] != 72 for item in results))
