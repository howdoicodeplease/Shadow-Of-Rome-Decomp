#ifndef RECOVERED_PL_COMMON_PL_MOVE_STEP_DIR_ADJUST_INIT_CPP
#define RECOVERED_PL_COMMON_PL_MOVE_STEP_DIR_ADJUST_INIT_CPP

#include "include/recovered_types.h"

// Recovered from pl_common.cpp: Pl_move_step_dir_adjust_init at 0x159230, 8 bytes, linkage Pl_move_step_dir_adjust_init__FP11classPLAYER, return void.
//
// Retail code: 1 store(s) through the object or
// a derived base (sw 1912) ending in jr ra.
// Member names come from the DWARF record for classPLAYER,
// resolved through its base-class chain.

void Pl_move_step_dir_adjust_init(classPLAYER* p0)
{
    p0->mpStep_target = 0;
}

#endif
