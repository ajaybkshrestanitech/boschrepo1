import pytest
import app


def setup_function():
    app.reset()


def test_average_and_max():
    app.ingest({"node": "n1", "room": "B2-101", "temp": 22.0, "co2": 600})
    app.ingest({"node": "n2", "room": "B2-101", "temp": 24.0, "co2": 900})
    s = app.summary()["B2-101"]
    assert s == {"readings": 2, "avg_temp": 23.0, "max_co2": 900, "alarm": False}


def test_alarm_when_co2_high():
    app.ingest({"node": "n3", "room": "Lab", "temp": 25.0, "co2": 1300})
    assert app.summary()["Lab"]["alarm"] is True


def test_rejects_incomplete_reading():
    with pytest.raises(ValueError):
        app.ingest({"node": "n1", "temp": 22.0})
