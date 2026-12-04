"""Runs only on lab agents (BENCH=hil, BENCH_HOST set). Skipped on cloud agents."""
import os
import pytest
from bench.instruments import ScpiBench
from bench.sequence import run_eol_sequence

pytestmark = pytest.mark.hil


@pytest.mark.skipif(os.environ.get("BENCH") != "hil", reason="needs a real bench (BENCH=hil)")
def test_eol_sequence_on_real_bench():
    bench = ScpiBench()
    try:
        steps = run_eol_sequence(bench)
    finally:
        bench.close()
    failed = [f"{s.name}={s.measured}" for s in steps if not s.passed]
    assert not failed, failed
