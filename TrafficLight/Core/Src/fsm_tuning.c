#include "fsm_tuning.h"
#include "global.h"

void fsm_tuning_enter(void) {
    status = TUNE_GREEN;
    tune_value = time_green;
}

void fsm_tuning_run(void) {
    // TODO: đợt 2
}
