#include "global.h"
#include "fsm_tuning.h"
#include "traffic_light.h"
#include "button.h"
void tuning_enter(void){
    traffic_show(BOTH_RED);
    draft = active;
    field = 0;
    invalid = 0;
}

uint8_t tuning_apply(void){
    if(invalid) return 0;
    active = draft;
    return 1;
}

void fsm_tuning_run(void){
    if(mode!=TUNING)return;
    if(button_take(KEY_NEXT)) field = !field;
    uint8_t plus = button_take(KEY_PLUS);
    uint8_t minus = button_take(KEY_MINUS);
    if(plus == minus) return;

    uint8_t *duration = field == 0 ? &draft.red : &draft.green;
    if(plus && *duration < 99) ++*duration;
    if(minus && *duration > 1) --*duration;

    invalid = draft.red <= draft.green;
    draft.amber = invalid ? 0 : draft.red - draft.green;
}
