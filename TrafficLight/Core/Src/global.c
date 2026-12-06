#include "global.h"

FSM_State status       = SAFE_ALL_RED;
Mode      current_mode = MODE_AUTO;
Mode      next_mode    = MODE_AUTO;
int       time_green   = 3;
int       time_amber   = 2;
int       tune_value   = 0;
