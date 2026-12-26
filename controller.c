#include "controller.h"
void tick(Controller *c, uint32_t now, int fresh, int valid, int temp, int enable, int reset) {
  if(fresh){ c->last_sample=now; c->initialized=1; }
  int healthy=c->initialized && (uint32_t)(now-c->last_sample)<=200 && valid && temp>=-20 && temp<=80;
  if(!healthy){ c->state=FAULT; c->pwm=0; return; }
  if(c->state==FAULT){ if(reset && !enable && fresh && temp<=65)c->state=IDLE; c->pwm=0; return; }
  if(!enable){ c->state=IDLE; c->pwm=0; return; }
  c->state=ACTIVE;
  if(temp<=30)c->pwm=0;
  else if(temp>=60)c->pwm=100;
  else c->pwm=(uint8_t)((temp-30)*100/30);
}
