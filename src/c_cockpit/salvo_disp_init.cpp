#ifndef RECOVERED_C_COCKPIT_SALVO_DISP_INIT_CPP
#define RECOVERED_C_COCKPIT_SALVO_DISP_INIT_CPP

#include "include/recovered_types.h"

// Recovered from c_cockpit.cpp: salvo_disp_init at 0x208c90, 92 bytes, linkage salvo_disp_init__12classCOCKPITFiii, return void.
//
// Retail code: 18 store(s) through the object or
// a derived base (sw 17496; sw 17500; sb 17520; sb 17521; sh 17460; sw 17524; sw 17528; sw 17532; sw 17536; sw 17540; sw 17544; sw 17548; sw 17552; sh 17462; sw 17480; sw 17468; sw 17464; sw 17472) ending in jr ra.
// One conditional branch skips to that return, which is
// rendered as an if.
// Member names come from the DWARF record for classCOCKPIT,
// resolved through its base-class chain.

void classCOCKPIT::salvo_disp_init(int p0, int p1, int p2)
{
    mMeter = p1;
    mMeter_max = p0;
    mSrno0 = 0;
    mSrno1 = 0;
    mSalvo_id = 65535;
    if ((p2 == 0)) {
        mSalvo_bit[0] = 0;
        mSalvo_bit[1] = 0;
        mSalvo_bit[2] = 0;
        mSalvo_bit[3] = 0;
        mSalvo_bit[4] = 0;
        mSalvo_bit[5] = 0;
        mSalvo_bit[6] = 0;
        mSalvo_bit[7] = 0;
    }
    mProduct_salvo_id = 65535;
    mDisp_total_salvo = 0;
    mSalvo_disp_timer = 0;
    mProduct_salvo_timer = 0;
    mAppeal_disp_timer = 0;
}

#endif
