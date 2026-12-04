"""Quality gate for the agent: run the labelled ticket set, compute accuracy, write JUnit XML.
Usage: python -m evals.run_eval --provider mock|azure --threshold 0.85 [--deployment gpt-4o-mini] [--temperature 0]"""
import argparse
import json
import pathlib
import sys
from xml.sax.saxutils import quoteattr

from agent.llm import make_llm
from agent.triage import TicketTriageAgent


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--provider", default="mock")
    ap.add_argument("--deployment")
    ap.add_argument("--temperature", type=float, default=0.0)
    ap.add_argument("--threshold", type=float, default=0.85)
    ap.add_argument("--out", default="eval-results.xml")
    a = ap.parse_args()

    agent = TicketTriageAgent(make_llm(a.provider, a.deployment), a.temperature)
    cases = [json.loads(l) for l in pathlib.Path(__file__).with_name("tickets.jsonl").read_text().splitlines() if l.strip()]
    rows, correct = [], 0
    for c in cases:
        r = agent.triage(c["text"])
        ok = r["category"] == c["category"] and r["priority"] == c["priority"]
        correct += ok
        rows.append((c, r, ok))
        print(f"{'OK  ' if ok else 'MISS'} {c['category']:>8}/{c['priority']} -> {r['category']:>8}/{r['priority']}  {c['text'][:60]}")

    acc = correct / len(cases)
    print(f"\nAccuracy: {acc:.0%} ({correct}/{len(cases)})  threshold: {a.threshold:.0%}")
    with open(a.out, "w") as f:
        f.write(f'<testsuite name="triage-eval" tests="{len(cases)}" failures="{len(cases) - correct}">\n')
        for c, r, ok in rows:
            fail = "" if ok else f'<failure message={quoteattr("expected " + c["category"] + "/" + c["priority"] + " got " + r["category"] + "/" + r["priority"])}/>'
            f.write(f'  <testcase name={quoteattr(c["text"][:80])}>{fail}</testcase>\n')
        f.write("</testsuite>\n")
    if acc < a.threshold:
        print("QUALITY GATE FAILED")
        sys.exit(1)
    print("QUALITY GATE PASSED")


if __name__ == "__main__":
    main()
