/* Educational Cortex-M3 emulation, using semihosting, not physical PWM. */
#include "controller.h"
#include <stddef.h>
#include <stdint.h>

void *memset(void *dst, int val, size_t n) {
    unsigned char *p=dst;
    while(n--) *p++=(unsigned char)val;
    return dst;
}
static int semihost(int op, const void *arg) {
    register int r0 __asm__("r0")=op;
    register const void *r1 __asm__("r1")=arg;
    __asm__ volatile ("bkpt 0xab" : "+r"(r0) : "r"(r1) : "memory");
    return r0;
}
static void write0(const char *s){(void)semihost(4,s);}
static void exit_target(int status) {
    const uint32_t args[2]={0x20026U,(uint32_t)status};
    (void)semihost(0x20,args);
    for(;;){}
}
static unsigned checks;
static void check(int pass,const char *message) {
    if(!pass){write0("FAIL: ");write0(message);write0("\n");exit_target(1);}
    ++checks;
}
static void output(void *context,uint8_t percent){*(uint8_t *)context=percent;}
void target_main(void) {
    Controller c={0};
    uint8_t pwm=255;
    ControllerInputs in={.now_ms=0,.fresh=1,.valid=1,.temperature_c=45,.enable=1,.reset=0};
    controller_step(&c,&in,output,&pwm);
    check(c.state==ACTIVE && pwm==50,"nominal PWM");
    in.now_ms=201;in.fresh=0;
    controller_step(&c,&in,output,&pwm);
    check(c.state==FAULT && pwm==0 && (c.fault_flags&FAULT_STALE),"stale watchdog");
    in.now_ms=202;in.fresh=1;
    controller_step(&c,&in,output,&pwm);
    check(c.state==FAULT && pwm==0,"fault latch");
    in.enable=0;in.reset=1;in.temperature_c=40;
    controller_step(&c,&in,output,&pwm);
    check(c.state==IDLE && c.fault_flags==0,"explicit recovery");
    in.now_ms=203;in.reset=0;in.enable=1;in.valid=0;
    controller_step(&c,&in,output,&pwm);
    check(c.state==FAULT && pwm==0 && (c.fault_flags&FAULT_INVALID),"invalid sample");
    check(c.fault_entries==2,"fault entry count");
    Controller wrap={0};
    tick(&wrap,UINT32_MAX-10U,1,1,60,1,0);
    tick(&wrap,10U,0,1,60,1,0);
    check(wrap.state==ACTIVE && wrap.pwm==100,"timer rollover");
    controller_step(&wrap,NULL,output,&pwm);
    check(wrap.state==FAULT && pwm==0,"null input fault");
    check(checks==8,"check count");
    write0("PASS: 8 Cortex-M3 emulated controller checks\n");
    exit_target(0);
}
