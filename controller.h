#ifndef CONTROLLER_H
#define CONTROLLER_H
#include <stdint.h>
typedef enum { IDLE, ACTIVE, FAULT } State;
typedef enum {
    FAULT_NONE=0, FAULT_NO_SAMPLE=1, FAULT_STALE=2,
    FAULT_INVALID=4, FAULT_RANGE=8, FAULT_STATE=16
} FaultReason;
typedef struct {
    State state;
    uint32_t last_sample;
    int initialized;
    uint8_t pwm;
    uint8_t fault_flags;
    uint32_t fault_entries;
} Controller;
typedef struct {
    uint32_t now_ms;
    int fresh, valid, temperature_c, enable, reset;
} ControllerInputs;
typedef void (*PwmWriter)(void *context, uint8_t percent);
/* Zero-initialize Controller; call tick regularly with monotonic modulo-32-bit time. */
void tick(Controller *c, uint32_t now, int fresh, int valid, int temp, int enable, int reset);
/* HAL seam: output driver is supplied by the caller. */
void controller_step(Controller *c, const ControllerInputs *in, PwmWriter write_pwm, void *context);
#endif
