# Interview guide

## One-minute overview
Host-testable C thermal-control state machine with PWM demand, stale-sample watchdog, latched faults and explicit reset. The system is organized around sample and time → health gate → idle / active / fault → pwm command. Testing is focused on observable behavior and boundary conditions. No physical MCU, RTOS scheduler or electrical hardware tested; control output is illustrative, not a safety system.

## Discussion questions
- Why latch a fault? Prevent unexpected restart.
- Why unsigned time delta? Correct rollover behavior for intervals below one wrap.
- How would you port it? Feed validated ADC samples and timer ticks through a HAL.
