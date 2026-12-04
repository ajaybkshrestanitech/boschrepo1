"""Service-ticket triage agent for eBike support: masks personal data, asks the LLM for
category + priority, validates the answer and applies safety rules."""
import json
import re

from agent.llm import CATEGORIES

SYSTEM_PROMPT = (
    "You triage Bosch eBike service tickets. Reply ONLY with JSON: "
    '{"category": one of ' + ", ".join(CATEGORIES) + ', "priority": "P1"|"P2"|"P3"}. '
    "Use P1 for safety issues (brakes, smoke, fire, overheating, accidents)."
)

_EMAIL = re.compile(r"[\w.+-]+@[\w-]+\.[\w.]+")
_PHONE = re.compile(r"\+?\d[\d \-]{8,}\d")
_SAFETY = re.compile(r"\b(smoke|fire|brake|brakes|accident|overheat\w*|hot)\b", re.I)


def mask_pii(text):
    """Guardrail: personal data never leaves the company boundary."""
    return _PHONE.sub("[PHONE]", _EMAIL.sub("[EMAIL]", text))


class TicketTriageAgent:
    def __init__(self, llm, temperature=0.0):
        self.llm = llm
        self.temperature = temperature

    def triage(self, ticket_text):
        safe_text = mask_pii(ticket_text)
        raw = self.llm.complete(SYSTEM_PROMPT, safe_text, self.temperature)
        try:
            data = json.loads(raw)
        except json.JSONDecodeError:
            data = {}
        category = data.get("category") if data.get("category") in CATEGORIES else "other"
        priority = data.get("priority") if data.get("priority") in ("P1", "P2", "P3") else "P3"
        if _SAFETY.search(ticket_text):           # rule beats model: safety is always P1
            priority = "P1"
        return {"category": category, "priority": priority, "masked_text": safe_text}
