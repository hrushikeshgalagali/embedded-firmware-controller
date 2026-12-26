#include "controller.h"
#include <assert.h>
#include <stdio.h>
int main(void){
  Controller c={0};
  tick(&c,0,1,1,45,1,0); assert(c.state==ACTIVE && c.pwm==50);
  tick(&c,201,0,1,45,1,0); assert(c.state==FAULT && c.pwm==0);
  tick(&c,202,1,1,45,1,1); assert(c.state==FAULT);
  tick(&c,203,1,1,45,0,1); assert(c.state==IDLE);
  tick(&c,204,1,1,81,1,0); assert(c.state==FAULT);
  tick(&c,205,1,1,66,0,1); assert(c.state==FAULT);
  tick(&c,206,1,1,65,0,1); assert(c.state==IDLE);
  tick(&c,UINT32_MAX-10,1,1,60,1,0); assert(c.pwm==100);
  tick(&c,10,0,1,60,1,0); assert(c.state==ACTIVE);
  tick(&c,11,1,0,60,1,0); assert(c.state==FAULT);
  puts("10 controller assertions passed"); return 0;
}
