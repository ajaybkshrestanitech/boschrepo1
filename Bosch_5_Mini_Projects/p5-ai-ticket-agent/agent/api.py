"""HTTP API: POST /triage {"text": "..."} -> {"category": "...", "priority": "..."}"""
import json
import os
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

from agent.llm import make_llm
from agent.triage import TicketTriageAgent

AGENT = TicketTriageAgent(make_llm(), float(os.environ.get("TEMPERATURE", "0")))


class Handler(BaseHTTPRequestHandler):
    def _send(self, code, body):
        data = json.dumps(body).encode()
        self.send_response(code)
        self.send_header("Content-Type", "application/json")
        self.end_headers()
        self.wfile.write(data)

    def do_GET(self):
        self._send(200, {"status": "UP"} if self.path == "/health" else {"error": "not found"})

    def do_POST(self):
        if self.path != "/triage":
            return self._send(404, {"error": "not found"})
        body = json.loads(self.rfile.read(int(self.headers.get("Content-Length", 0))) or b"{}")
        result = AGENT.triage(body.get("text", ""))
        self._send(200, {"category": result["category"], "priority": result["priority"]})

    def log_message(self, *args):
        pass


if __name__ == "__main__":
    port = int(os.environ.get("PORT", "8000"))
    print(f"triage agent on :{port}", flush=True)
    ThreadingHTTPServer(("0.0.0.0", port), Handler).serve_forever()
