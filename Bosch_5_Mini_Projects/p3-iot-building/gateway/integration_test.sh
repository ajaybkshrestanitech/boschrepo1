#!/usr/bin/env bash
# Starts the gateway image, posts readings like the sensor nodes do, checks the summary.
set -euo pipefail
IMAGE=${1:-iot-gateway:local}
docker run -d --rm --name gw-test -p 8080:8080 "$IMAGE" >/dev/null
trap 'docker stop gw-test >/dev/null' EXIT
for i in $(seq 1 20); do curl -sf localhost:8080/health >/dev/null && break; sleep 0.5; done
curl -sf localhost:8080/health; echo
post() { curl -sf -X POST -H 'Content-Type: application/json' -d "$1" localhost:8080/telemetry >/dev/null; }
post '{"node":"n1","room":"B2-101","temp":22.0,"co2":600,"alarm":false}'
post '{"node":"n2","room":"B2-101","temp":24.0,"co2":900,"alarm":false}'
post '{"node":"n3","room":"Lab","temp":25.0,"co2":1300,"alarm":true}'
SUMMARY=$(curl -sf localhost:8080/summary); echo "$SUMMARY"
echo "$SUMMARY" | grep -q '"B2-101": {"readings": 2, "avg_temp": 23.0' || { echo "FAIL: B2-101 summary"; exit 1; }
echo "$SUMMARY" | grep -q '"Lab": {"readings": 1, "avg_temp": 25.0, "max_co2": 1300, "alarm": true' || { echo "FAIL: Lab alarm"; exit 1; }
echo "INTEGRATION TEST PASSED"
