# Verification and hardware interface

| Requirement | Executed check |
|---|---|
| PWM 0–100%, linear between 30 and 60 °C | Sweep -25 through 85 °C |
| Invalid sensor/range/stale sample produces latched fault | Directed assertions and seeded fault injection |
| Recovery requires disabled, reset, fresh valid sample, <=65 °C | Original tests and extended invariants |
| Monotonic modulo 32-bit timing | Explicit boundary and seeded run starting near rollover |
| Fault reason bits and saturating event counter | Targeted assertions |
| HAL output callback | Host fake PWM driver checks |

Run make test, make sanitize, make analyze. Local GCC 14.2: strict -Werror -Wconversion -Wshadow -pedantic build, 10 original assertions, 111 temperature sweep cases, 20,000 deterministic random ticks and additional targeted tests passed. Address/undefined-behaviour sanitizers passed with local leak detection disabled (container ptrace constraint); CI uses default sanitizer options. GCC -fanalyzer reported no diagnostic. Host object text 760 bytes, data/bss 0 with the local unoptimized build; not MCU flash/RAM usage or timing evidence.

Call tick periodically with modulo-32-bit monotonic millisecond timestamps, valid sensor status and latest temperature (including between fresh samples). Configure hardware PWM separately; pass controller_step a callback that writes the demand. Use an independent hardware watchdog and hardware safety mechanisms where required; this educational core is not certified safety firmware. Physical MCU, RTOS and pin-level timing remain untested.
