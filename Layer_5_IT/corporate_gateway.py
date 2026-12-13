#!/usr/bin/env python3
"""
Layer 5 (Enterprise IT) - corporate gateway.

Represents the internet-facing IT asset that an external, black-box attacker
reaches first: a remote-access / employee portal (Purdue Level 4/5). In the
Phase 2 attack model this host is the initial foothold. From here the attacker
must pivot through the IT/OT DMZ (see ../DMZ) to reach the control network - it
has no direct route to the PLC.

Scaffold only: it serves a static portal and a status endpoint. The specific
weakness used as the foothold (for example exposed admin or weak credentials) is
introduced as part of the Phase 2 study.

Usage:
    python3 corporate_gateway.py [bind_ip=0.0.0.0] [port=8080]
"""

import json
import sys
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

PORTAL = b"""<!doctype html><meta charset="utf-8">
<title>Northwind Power - Employee Portal</title>
<h1>Northwind Power - Remote Access Portal</h1>
<p>Corporate IT zone (Purdue Level 4/5). Authorized employees only.</p>
<form>
  <input placeholder="username">
  <input type="password" placeholder="password">
  <button>Sign in</button>
</form>
"""


class Handler(BaseHTTPRequestHandler):
    def _send(self, code, body, ctype="text/html"):
        self.send_response(code)
        self.send_header("Content-Type", ctype)
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def do_GET(self):
        if self.path == "/status":
            body = json.dumps({"zone": "IT", "level": "4/5",
                               "service": "corporate-gateway"}).encode()
            self._send(200, body, "application/json")
        else:
            self._send(200, PORTAL)

    def log_message(self, *args):
        pass  # keep the console quiet


def main():
    ip = sys.argv[1] if len(sys.argv) > 1 else "0.0.0.0"
    port = int(sys.argv[2]) if len(sys.argv) > 2 else 8080
    print(f"[IT] corporate gateway on {ip}:{port} (Purdue Level 4/5, internet-facing)")
    ThreadingHTTPServer((ip, port), Handler).serve_forever()


if __name__ == "__main__":
    main()
