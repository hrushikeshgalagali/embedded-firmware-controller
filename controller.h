#ifndef CONTROLLER_H
#define CONTROLLER_H
#include <stdint.h>
typedef enum { IDLE, ACTIVE, FAULT } State;
typedef struct { State state; uint32_t last_sample; int initialized; uint8_t pwm; } Controller;
void tick(Controller *c, uint32_t now, int fresh, int valid, int temp, int enable, int reset);
#endif
