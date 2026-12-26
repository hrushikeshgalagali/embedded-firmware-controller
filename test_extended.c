#include "controller.h"
#include <assert.h>
#include <stdio.h>
#include <stddef.h>
static uint32_t rng=2026U;
static uint32_t next(void) { rng ^= rng<<13; rng ^= rng>>17; rng ^= rng<<5; return rng; }
static void output(void *ctx,uint8_t pwm) { *(uint8_t *)ctx=pwm; }
int main(void) {
    unsigned cases=0;
    for (int t=-25;t<=85;++t) {
        Controller c={0}; tick(&c,0,1,1,t,1,0);
        if (t< -20 || t>80) {
            assert(c.state==FAULT && c.pwm==0 && (c.fault_flags&FAULT_RANGE));
        } else {
            unsigned expected=t<=30?0U:t>=60?100U:(unsigned)((t-30)*100/30);
            assert(c.state==ACTIVE && c.pwm==expected);
        }
        ++cases;
    }
    Controller c={0};
    tick(&c,0,0,1,50,1,0); assert(c.state==FAULT && c.fault_flags==FAULT_NO_SAMPLE);
    tick(&c,1,1,1,50,0,1); assert(c.state==IDLE && c.fault_flags==0);
    tick(&c,201,0,1,50,1,0); assert(c.state==ACTIVE);
    tick(&c,202,0,1,50,1,0); assert(c.state==FAULT && (c.fault_flags&FAULT_STALE));
    tick(&c,203,1,0,90,0,1); assert((c.fault_flags&(FAULT_INVALID|FAULT_RANGE))==(FAULT_INVALID|FAULT_RANGE));
    assert(c.fault_entries==2);
    tick(&c,204,1,1,65,0,1); assert(c.state==IDLE);
    c.state=(State)99; tick(&c,205,1,1,50,1,0);
    assert(c.state==FAULT && c.pwm==0 && (c.fault_flags&FAULT_STATE));
    c.fault_entries=UINT32_MAX; c.state=IDLE;
    tick(&c,206,1,0,50,1,0); assert(c.fault_entries==UINT32_MAX);
    uint8_t observed=255;
    ControllerInputs in={207,1,1,45,0,1};
    controller_step(&c,&in,output,&observed); assert(observed==0 && c.state==IDLE);
    in.enable=1; in.reset=0; controller_step(&c,&in,output,&observed); assert(observed==50);
    controller_step(&c,NULL,output,&observed); assert(c.state==FAULT && observed==0);
    controller_step(NULL,&in,output,&observed); assert(observed==0);
    c=(Controller){0}; uint32_t now=UINT32_MAX-100;
    for (unsigned i=0;i<20000;++i) {
        now += next()%20U;
        int fresh=(int)(next()%4U==0),valid=(int)(next()%10U!=0);
        int temp=(int)(next()%120U)-25,enable=(int)(next()%2U),reset=(int)(next()%2U);
        State previous=c.state;
        tick(&c,now,fresh,valid,temp,enable,reset);
        assert(c.pwm<=100);
        if(c.state!=ACTIVE) assert(c.pwm==0);
        if(previous==FAULT && !(fresh && valid && !enable && reset && temp>=-20 && temp<=65))
            assert(c.state==FAULT);
        if(!valid || temp< -20 || temp>80) assert(c.state==FAULT);
        ++cases;
    }
    printf("Extended tests passed: %u temperature/random scenarios plus targeted faults, HAL, stale and rollover checks\n",cases);
    return 0;
}
