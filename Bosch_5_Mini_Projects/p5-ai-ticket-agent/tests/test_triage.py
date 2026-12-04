import json
from agent.llm import MockLLM
from agent.triage import TicketTriageAgent, mask_pii

agent = TicketTriageAgent(MockLLM())


def test_battery_ticket():
    assert agent.triage("Battery not charging")["category"] == "battery"


def test_safety_words_force_p1():
    assert agent.triage("Display flickers and I smell smoke")["priority"] == "P1"


def test_pii_is_masked_before_llm():
    masked = mask_pii("mail me at a.b@bosch.com or +91 98450 12345")
    assert "[EMAIL]" in masked and "[PHONE]" in masked and "bosch.com" not in masked


def test_invalid_llm_output_falls_back_safely():
    class BrokenLLM:
        def complete(self, *a, **k):
            return "not json"
    r = TicketTriageAgent(BrokenLLM()).triage("hello")
    assert r["category"] == "other" and r["priority"] == "P3"


def test_unknown_category_rejected():
    class WeirdLLM:
        def complete(self, *a, **k):
            return json.dumps({"category": "rocket", "priority": "P9"})
    r = TicketTriageAgent(WeirdLLM()).triage("hello")
    assert r == {"category": "other", "priority": "P3", "masked_text": "hello"}
