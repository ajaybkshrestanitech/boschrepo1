"""Edge gateway: receives sensor-node telemetry and serves a per-room summary.
Standard library only, so the same image builds for amd64 and arm64 (e.g. Raspberry Pi / industrial gateway).
POST /telemetry   {"node":"n1","room":"B2-101","temp":23.4,"co2":650,"alarm":false}
GET  /summary     {"B2-101":{"readings":3,"avg_temp":23.1,"max_co2":900,"alarm":false}}
GET  /health      {"status":"UP"}
"""
import json
import os
import threading
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

_lock = threading.Lock()
_rooms = {}


def ingest(reading):
    for key in ("node", "room", "temp", "co2"):
        if key not in reading:
            raise ValueError(f"missing field: {key}")
    room = str(reading["room"])
    with _lock:
        r = _rooms.setdefault(room, {"readings": 0, "temp_sum": 0.0, "max_co2": 0, "alarm": False})
        r["readings"] += 1
        r["temp_sum"] += float(reading["temp"])
        r["max_co2"] = max(r["max_co2"], int(reading["co2"]))
        r["alarm"] = r["alarm"] or bool(reading.get("alarm", False)) or int(reading["co2"]) > 1200


def summary():
    with _lock:
        return {room: {"readings": r["readings"],
                       "avg_temp": round(r["temp_sum"] / r["readings"], 1),
                       "max_co2": r["max_co2"],
                       "alarm": r["alarm"]} for room, r in _rooms.items()}


def reset():
    with _lock:
        _rooms.clear()


class Handler(BaseHTTPRequestHandler):
    def _send(self, code, body):
        data = json.dumps(body).encode()
        self.send_response(code)
        self.send_header("Content-Type", "application/json")
        self.send_header("Content-Length", str(len(data)))
        self.end_headers()
        self.wfile.write(data)

    def do_GET(self):
        if self.path == "/health":
            return self._send(200, {"status": "UP", "arch": os.uname().machine})
        if self.path == "/summary":
            return self._send(200, summary())
        return self._send(404, {"error": "not found"})

    def do_POST(self):
        if self.path != "/telemetry":
            return self._send(404, {"error": "not found"})
        try:
            body = json.loads(self.rfile.read(int(self.headers.get("Content-Length", 0))))
            ingest(body)
            return self._send(202, {"accepted": True})
        except (ValueError, json.JSONDecodeError) as exc:
            return self._send(400, {"error": str(exc)})

    def log_message(self, *args):
        pass


if __name__ == "__main__":
    port = int(os.environ.get("PORT", "8080"))
    print(f"gateway listening on :{port}", flush=True)
    ThreadingHTTPServer(("0.0.0.0", port), Handler).serve_forever()
