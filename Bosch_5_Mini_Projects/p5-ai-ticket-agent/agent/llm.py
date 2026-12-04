"""LLM clients. MockLLM is deterministic (unit tests, CI without secrets);
AzureOpenAILLM calls an Azure OpenAI chat deployment (standard library only)."""
import json
import os
import urllib.request

CATEGORIES = ["battery", "motor", "display", "app", "other"]

_KEYWORDS = {
    "battery": ["battery", "charge", "charging", "charger", "range", "cell"],
    "motor": ["motor", "assist", "noise", "torque", "grinding", "pedal"],
    "display": ["display", "screen", "kiox", "dim", "pixel", "brightness"],
    "app": ["app", "bluetooth", "login", "sync", "pairing", "update"],
}


class MockLLM:
    """Keyword model that mimics the JSON the real model returns."""
    def __init__(self, keywords=None):
        self.keywords = keywords or _KEYWORDS

    def complete(self, system_prompt, user_text, temperature=0.0):
        text = user_text.lower()
        scores = {c: sum(text.count(k) for k in kws) for c, kws in self.keywords.items()}
        best = max(scores, key=scores.get)
        category = best if scores[best] > 0 else "other"
        urgent = any(w in text for w in ("smoke", "fire", "brake", "accident", "hot"))
        return json.dumps({"category": category, "priority": "P1" if urgent else "P3"})


class AzureOpenAILLM:
    def __init__(self, deployment=None):
        self.endpoint = os.environ["AZURE_OPENAI_ENDPOINT"].rstrip("/")
        self.key = os.environ["AZURE_OPENAI_API_KEY"]
        self.deployment = deployment or os.environ["AZURE_OPENAI_DEPLOYMENT"]
        self.api_version = os.environ.get("AZURE_OPENAI_API_VERSION", "2024-10-21")

    def complete(self, system_prompt, user_text, temperature=0.0):
        url = (f"{self.endpoint}/openai/deployments/{self.deployment}/chat/completions"
               f"?api-version={self.api_version}")
        body = {"messages": [{"role": "system", "content": system_prompt},
                             {"role": "user", "content": user_text}],
                "temperature": temperature,
                "response_format": {"type": "json_object"}}
        req = urllib.request.Request(url, data=json.dumps(body).encode(),
                                     headers={"Content-Type": "application/json", "api-key": self.key})
        with urllib.request.urlopen(req, timeout=60) as resp:
            return json.loads(resp.read())["choices"][0]["message"]["content"]


def make_llm(provider=None, deployment=None):
    provider = provider or os.environ.get("LLM_PROVIDER", "mock")
    return AzureOpenAILLM(deployment) if provider == "azure" else MockLLM()
