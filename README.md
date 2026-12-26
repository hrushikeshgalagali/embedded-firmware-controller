# Fail-safe Embedded Control Core

[![Verification](https://github.com/hrushikeshgalagali/embedded-firmware-controller/actions/workflows/ci.yml/badge.svg)](https://github.com/hrushikeshgalagali/embedded-firmware-controller/actions/workflows/ci.yml)

Host-testable C thermal-control state machine with PWM demand, stale-sample watchdog, latched faults and explicit reset.

**Provenance:** New AI-assisted portfolio project prepared for Hrushikesh Galagali to study, extend and demonstrate.

## Architecture
Sample and time → health gate → IDLE / ACTIVE / FAULT → PWM command.

## Run and test
```sh
make test
```

## Scope and limitations
No physical MCU, RTOS scheduler or electrical hardware tested; control output is illustrative, not a safety system.

See [interview guide](docs/INTERVIEW.md). No claim of hardware deployment or personal authorship of AI-generated implementation.

## License
MIT for this new implementation. See LICENSE.

## Verification
See TEST_RESULTS.txt for local run. The GitHub Actions verification workflow passed on the initial published implementation.
