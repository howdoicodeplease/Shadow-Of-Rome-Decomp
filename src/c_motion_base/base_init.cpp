#ifndef RECOVERED_C_MOTION_BASE_BASE_INIT_CPP
#define RECOVERED_C_MOTION_BASE_BASE_INIT_CPP

#include "include/recovered_types.h"

// Recovered from c_motion_base.cpp: base_init at 0x23c140, 184 bytes, linkage base_init__16classMOTION_BASEFv, return void.
//
// Retail code: 43 store(s) through the object or
// a derived base (sw 16; sw 20; sw 24; sw 28; sw 32; sw 36; sw 40; sw 44; sw 48; sw 52; sw 64; sw 68; sw 72; sw 76; sw 80; sw 84; sw 88; sw 92; sw 96; sw 100; sw 108; sw 112; sw 104; sw 124; sw 128; sw 132; sw 136; sw 140; sw 144; sw 148; sw 152; sw 156; sw 160; sw 164; sw 168; sw 172; sh 176; sb 178; sb 179; sb 180; sb 181; sb 182; sb 183) ending in jr ra.
// Member names come from the DWARF record for classMOTION_BASE,
// resolved through its base-class chain.

void classMOTION_BASE::base_init()
{
    mPos_old_sub[0] = 0;
    mPos_old_sub[1] = 0;
    mPos_old_sub[2] = 0;
    mPos_old_sub[3] = 0;
    mFloor_normal[0] = 0;
    mFloor_normal[1] = 0;
    mFloor_normal[2] = 0;
    mFloor_normal[3] = 0;
    mFloor_at_no = -1;
    mCommon_attr = 1;
    mJnt_fix_pos[0] = 0;
    mJnt_fix_pos[1] = 0;
    mJnt_fix_pos[2] = 0;
    mJnt_fix_pos[3] = 0;
    mpModel = 0;
    mpWep_model = 0;
    mpSlope_adj_work = 0;
    mpFall_down_work = 0;
    mpMotion_set_own = 0;
    mpMotion_move_own = 0;
    mpMotion_set_own_data = 0;
    mpMotion_move_own_data = 0;
    mpMotion_hokan_own = 0;
    mpMotion_data = 0;
    mpJoint_kind = 0;
    mpJoint_no = 0;
    mpOfs = 0;
    mpSeq = 0;
    mHokan_frame_max = 0;
    mHokan_frame = 0;
    mAttribute = 0;
    mSequence = 0;
    mSequence_old = 0;
    mSequence_mask = 0;
    mResult = 0;
    mFrame_no = 0;
    mFrame_no_max = 0;
    mMotion_no = 0;
    mMotion_no_old = 0;
    mJoint_num = 0;
    mJnt_fix_no = 0;
    mWep_jnt_no_top = 0;
    mMotion_type = 0;
}

#endif
