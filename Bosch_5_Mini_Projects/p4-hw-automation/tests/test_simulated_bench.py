import pytest
from bench.instruments import SimulatedBench
from bench.sequence import run_eol_sequence


def test_eol_sequence_passes_on_good_ecu():
    steps = run_eol_sequence(SimulatedBench())
    for s in steps:
        assert s.passed, f"{s.name}: {s.measured}"


def test_overcurrent_fault_is_detected():
    steps = run_eol_sequence(SimulatedBench(fault="overcurrent"))
    load = next(s for s in steps if s.name.startswith("load current"))
    assert not load.passed


def test_voltage_limit_rejected():
    with pytest.raises(ValueError):
        SimulatedBench().set_voltage(48.0)


def test_no_current_when_output_off():
    b = SimulatedBench()
    b.set_voltage(12.0)
    assert b.measure_current() == 0.0
