"""Instrument drivers for the ECU end-of-line test bench.
SimulatedBench  - pure software model (cloud agents, every pull request)
ScpiBench       - real bench: programmable power supply + relay card speaking SCPI over TCP (lab agents)
"""
import os
import socket


class SimulatedBench:
    """Behaves like a 12 V ECU on a bench supply: ~0.35 A idle, ~1.2 A when the load relay is on."""
    name = "simulator"

    def __init__(self, fault=None):
        self.voltage = 0.0
        self.output = False
        self.relays = {}
        self.fault = fault or os.environ.get("SIM_FAULT")   # e.g. "overcurrent" to rehearse a failure

    def set_voltage(self, volts):
        if not 0.0 <= volts <= 30.0:
            raise ValueError("voltage out of range")
        self.voltage = volts

    def output_on(self, on=True):
        self.output = on

    def set_relay(self, channel, closed):
        self.relays[channel] = closed

    def measure_current(self):
        if not self.output or self.voltage < 6.0:
            return 0.0
        base = 0.35 * self.voltage / 12.0
        load = 0.85 if self.relays.get(1) else 0.0
        if self.fault == "overcurrent":
            load += 2.0
        return round(base + load, 3)

    def close(self):
        self.output = False


class ScpiBench:
    """Real lab bench. BENCH_HOST / BENCH_PORT point to the instrument's LAN interface."""
    name = "hil"

    def __init__(self, host=None, port=None, timeout=5.0):
        host = host or os.environ["BENCH_HOST"]
        port = int(port or os.environ.get("BENCH_PORT", "5025"))
        self.sock = socket.create_connection((host, port), timeout=timeout)

    def _cmd(self, text):
        self.sock.sendall((text + "\n").encode())

    def _query(self, text):
        self._cmd(text)
        return self.sock.recv(1024).decode().strip()

    def set_voltage(self, volts):
        self._cmd(f"VOLT {volts:.2f}")

    def output_on(self, on=True):
        self._cmd(f"OUTP {'ON' if on else 'OFF'}")

    def set_relay(self, channel, closed):
        self._cmd(f"ROUT:{'CLOS' if closed else 'OPEN'} (@{channel})")

    def measure_current(self):
        return float(self._query("MEAS:CURR?"))

    def close(self):
        try:
            self.output_on(False)
        finally:
            self.sock.close()


def open_bench():
    """BENCH=hil selects real hardware; anything else uses the simulator."""
    return ScpiBench() if os.environ.get("BENCH") == "hil" else SimulatedBench()
