#ifndef RECOVERED_C_ENEMY_PLOT_INIT_CPP
#define RECOVERED_C_ENEMY_PLOT_INIT_CPP

#include "include/recovered_types.h"

// Recovered from c_enemy_plot.cpp: init at 0x3179c0, 36 bytes, linkage init__15classENEMY_PLOTFv, return void.
//
// Retail code: 8 store(s) through the object or
// a derived base (sw 0; sw 4; sw 8; sw 16; sw 20; sw 24; sw 28; sw 32) ending in jr ra.
// Member names come from the DWARF record for classENEMY_PLOT,
// resolved through its base-class chain.

void classENEMY_PLOT::init()
{
    mEmr_course_num = 0;
    mpEmr_course_adr = 0;
    mIndicate_area_num = 0;
    mIndicate_area_id_num[0] = 0;
    mIndicate_area_id_num[1] = 0;
    mIndicate_area_id_num[2] = 0;
    mIndicate_area_id_num[3] = 0;
    mIndicate_area_id_num[4] = 0;
}

#endif
