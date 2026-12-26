#include "controller.h"
#include <stddef.h>
static void enter_fault(Controller *c, uint8_t reasons) {
    if (c->state != FAULT && c->fault_entries != UINT32_MAX) ++c->fault_entries;
    c->state = FAULT;
    c->fault_flags = (uint8_t)(c->fault_flags | reasons);
    c->pwm = 0;
}
void tick(Controller *c, uint32_t now, int fresh, int valid, int temp, int enable, int reset) {
    if (c == NULL) return;
    uint8_t reasons = FAULT_NONE;
    if (c->state != IDLE && c->state != ACTIVE && c->state != FAULT) reasons |= FAULT_STATE;
    if (fresh) { c->last_sample=now; c->initialized=1; }
    if (!c->initialized) reasons |= FAULT_NO_SAMPLE;
    else if ((uint32_t)(now-c->last_sample)>200U) reasons |= FAULT_STALE;
    if (!valid) reasons |= FAULT_INVALID;
    if (temp < -20 || temp > 80) reasons |= FAULT_RANGE;
    if (reasons != FAULT_NONE) { enter_fault(c,reasons); return; }
    if (c->state == FAULT) {
        if (reset && !enable && fresh && temp<=65) {
            c->state=IDLE; c->fault_flags=FAULT_NONE;
        }
        c->pwm=0; return;
    }
    if (!enable) { c->state=IDLE; c->pwm=0; return; }
    c->state=ACTIVE;
    if (temp<=30) c->pwm=0;
    else if (temp>=60) c->pwm=100;
    else c->pwm=(uint8_t)((temp-30)*100/30);
}
void controller_step(Controller *c, const ControllerInputs *in, PwmWriter write_pwm, void *context) {
    if (in == NULL) {
        if (c != NULL) enter_fault(c,FAULT_INVALID);
    } else {
        tick(c,in->now_ms,in->fresh,in->valid,in->temperature_c,in->enable,in->reset);
    }
    if (write_pwm != NULL) write_pwm(context,c == NULL ? 0 : c->pwm);
}
