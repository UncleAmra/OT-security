#!/usr/bin/env python3
"""
IT/OT DMZ (Purdue Level 3.5) - data historian relay.

The single authorized conduit between the IT zone and the OT control network. It
polls the PLC's holding registers over Modbus/TCP (read-only, FC03) and serves
the latest snapshot as JSON to the IT zone over HTTP. IT hosts never talk to the
PLC directly; only this relay does, and only this relay is allowed through the
firewalls (see firewall/).

Read-only by design - it issues no writes to the PLC. In the Phase 2 study this
is the node an attacker must compromise or abuse to turn a read-only conduit into
a control-network foothold.

Usage:
    python3 historian_relay.py <plc_ip> [plc_port=5020] [http_port=8086]
"""

import json
import socket
import struct
import sys
import threading
import time
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

PLC_IP = "127.0.0.1"
PLC_PORT = 5020
POLL_SECONDS = 1.0

_latest = {"ts": 0, "registers": []}
_lock = threading.Lock()


def _recv_exact(sock, n):
    buf = b""
    while len(buf) < n:
        chunk = sock.recv(n - len(buf))
        if not chunk:
            raise IOError("PLC closed the connection")
        buf += chunk
    return buf


def read_registers(count=64):
    """FC03 read of holding registers 0..count-1."""
    with socket.create_connection((PLC_IP, PLC_PORT), timeout=3) as s:
        s.sendall(struct.pack(">HHHBBHH", 1, 0, 6, 1, 3, 0, count))
        _, _, length, _ = struct.unpack(">HHHB", _recv_exact(s, 7))
        pdu = _recv_exact(s, length - 1)
        return list(struct.unpack(f">{count}H", pdu[2:2 + pdu[1]]))


def poll_loop():
    global _latest
    while True:
        try:
            regs = read_registers()
            with _lock:
                _latest = {"ts": time.time(), "registers": regs}
        except OSError:
            pass  # PLC unreachable this tick; keep the last snapshot
        time.sleep(POLL_SECONDS)


class Handler(BaseHTTPRequestHandler):
    def do_GET(self):
        with _lock:
            body = json.dumps(_latest).encode()
        self.send_response(200)
        self.send_header("Content-Type", "application/json")
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def log_message(self, *args):
        pass


def main():
    global PLC_IP, PLC_PORT
    if len(sys.argv) < 2:
        print(__doc__)
        return 2
    PLC_IP = sys.argv[1]
    PLC_PORT = int(sys.argv[2]) if len(sys.argv) > 2 else 5020
    http_port = int(sys.argv[3]) if len(sys.argv) > 3 else 8086

    threading.Thread(target=poll_loop, daemon=True).start()
    print(f"[DMZ] historian relay: polling PLC {PLC_IP}:{PLC_PORT}, "
          f"serving JSON on :{http_port} (read-only)")
    ThreadingHTTPServer(("0.0.0.0", http_port), Handler).serve_forever()


if __name__ == "__main__":
    sys.exit(main())
