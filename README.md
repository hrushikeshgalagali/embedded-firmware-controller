# Fail-safe Embedded Control Core

[![Verification](https://github.com/hrushikeshgalagali/embedded-firmware-controller/actions/workflows/ci.yml/badge.svg)](https://github.com/hrushikeshgalagali/embedded-firmware-controller/actions/workflows/ci.yml)

Host-testable C thermal-control state machine with PWM demand, stale-sample watchdog, latched faults and explicit reset.

**Provenance:** New AI-assisted portfolio project prepared for study, extension and demonstration.

## Architecture
```mermaid
stateDiagram-v2
  [*] --> IDLE
  IDLE --> ACTIVE: valid sample and enable
  ACTIVE --> IDLE: disable
  IDLE --> FAULT: invalid/stale sample
  ACTIVE --> FAULT: invalid/stale sample
  FAULT --> IDLE: fresh valid sample, reset, disabled, <=65°C
```
A HAL callback emits the bounded PWM command; latched diagnostic bits distinguish no sample, stale sample, invalid sensor, range and invalid state. Fault-entry count saturates rather than wrapping.

## Run and test
```sh
make test
make sanitize
make analyze
```

## Scope and limitations
No physical MCU, RTOS scheduler or electrical hardware tested; control output is illustrative, not a safety system.

See [interview guide](docs/INTERVIEW.md). No claim of hardware deployment or personal authorship of AI-generated implementation.

## License
MIT for this new implementation. See LICENSE.

## Verification
See [verification details](docs/VERIFICATION.md). Local GCC 14.2 strict warning build, 10 original assertions, 20,111 temperature/random scenarios and additional targeted fault/HAL tests passed. ASan/UBSan passed locally with leak detection disabled due to container restrictions; GCC static analyzer reported no diagnostic. CI independently runs the same tests and sanitizers.
