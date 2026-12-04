"""End-of-line test sequence for a 12 V brake ECU: power-up, idle current, load current, undervoltage."""
from dataclasses import dataclass


@dataclass
class Step:
    name: str
    measured: float
    low: float
    high: float

    @property
    def passed(self):
        return self.low <= self.measured <= self.high


def run_eol_sequence(bench):
    steps = []
    bench.set_voltage(12.0)
    bench.output_on(True)
    steps.append(Step("idle current @12V (A)", bench.measure_current(), 0.20, 0.50))

    bench.set_relay(1, True)                                  # switch on actuator load
    steps.append(Step("load current @12V (A)", bench.measure_current(), 0.90, 1.60))
    bench.set_relay(1, False)

    bench.set_voltage(5.0)                                    # undervoltage: ECU must shut down
    steps.append(Step("current @5V undervoltage (A)", bench.measure_current(), 0.0, 0.05))

    bench.output_on(False)
    return steps


if __name__ == "__main__":
    from bench.instruments import open_bench
    b = open_bench()
    try:
        results = run_eol_sequence(b)
    finally:
        b.close()
    for s in results:
        print(f"{'PASS' if s.passed else 'FAIL'}  {s.name:<32} {s.measured:7.3f}  [{s.low} .. {s.high}]")
    raise SystemExit(0 if all(s.passed for s in results) else 1)
