# brake-ecu-fw

Sample **Brake-by-Wire ECU** firmware used in the Azure DevOps training (BoschOrg1).
It builds on a normal PC with `gcc`, so the CI pipeline needs no cross-compiler or hardware.

## What it does
| Module | File | Purpose |
|---|---|---|
| Sensor plausibility | `src/sensor_plaus.c` | Compares two brake pressure sensors; latches a fault if they differ by more than 10 % for 200 ms (SYS-REQ-12) |
| Brake control | `src/brake_ctrl.c` | Converts pedal % to brake torque; limits torque in fault mode; brake light; Hill Hold / Auto Hold |
| Variant config | `inc/oem_config.h` | Compile-time feature toggles for OEM A, B and C |
| Simulator | `src/main.c` | Runs a short scenario and prints the results |
| Unit tests | `test/test_sensor_plaus.c` | 10 simple checks, no test framework needed |

## Build and test
```bash
make            # build simulator for OEM A
make run        # build and run the simulation
make test       # build and run unit tests
make OEM=B test # test another variant (A, B or C)
make clean
```
On Windows, use **WSL** or **MSYS2/MinGW** (`gcc` + `make`), or just let the Azure Pipeline build it.

## Variants
| Feature | OEM A | OEM B | OEM C |
|---|---|---|---|
| Hill Hold | Yes | No | Yes |
| Auto Hold | No | Yes | Yes |

## Contributing
1. Start from a work item in Azure Boards.
2. Branch: `feature/<ID>-short-name`.
3. Commit message: `<what changed> #<ID>`.
4. Open a pull request to `main` (2 reviewers, green build, comments resolved).
