#include "global.h"
#include "fsm_manual.h"
#include "traffic_light.h"
#include "button.h"
#include "software_timer.h"

void manual_enter(void){
    traffic_show(BOTH_RED);
}

void fsm_manual_run(void){
    if(mode != MANUAL) return;
    uint8_t next_pressed = button_take(KEY_NEXT);
    if(phase == R1_AMBER || phase == R2_AMBER){
        if(timer_expired()) traffic_show(phase == R1_AMBER ? R2_GREEN : R1_GREEN);
        return;
    }
    if(!next_pressed) return;
    if(phase == BOTH_RED){
        traffic_show(R1_GREEN);
        return;
    }
    traffic_show(phase == R1_GREEN ? R1_AMBER : R2_AMBER);
    timer_set(100u * active.amber);
}
