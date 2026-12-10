#ifndef RECOVERED_C_CHARACTER_QUICK_SHOT_INIT_CPP
#define RECOVERED_C_CHARACTER_QUICK_SHOT_INIT_CPP

#include "include/recovered_types.h"

// Recovered from c_character.cpp: quick_shot_init at 0x1ba120, 16 bytes, linkage quick_shot_init__14classCHARACTERFss, return void.
//
// Retail code: 3 store(s) through the object or
// a derived base (sh 1514; sb 1516; sb 1517) ending in jr ra.
// Member names come from the DWARF record for classCHARACTER,
// resolved through its base-class chain.

void classCHARACTER::quick_shot_init(short p0, short p1)
{
    mQuick_shot_timer = p0;
    mQuick_shot_cnt = p1;
    mQuick_shot_flag = 0;
}

#endif
