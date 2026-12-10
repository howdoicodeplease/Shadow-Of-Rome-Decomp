#ifndef RECOVERED_C_ENEMY_MAN_INIT_CPP
#define RECOVERED_C_ENEMY_MAN_INIT_CPP

#include "include/recovered_types.h"

// Recovered from c_enemy_man.cpp: init at 0x1d71f0, 208 bytes, linkage init__14classENEMY_MANFv, return void.
//
// Retail code: 46 store(s) through the object or
// a derived base (sb 0; sb 1; sb 2; sb 3; sb 582; sw 16; sh 20; sh 22; sw 24; sh 28; sb 30; sb 31; sb 13; sb 456; sw 536; sb 457; sb 460; sb 447; sb 448; sh 14; sw 40; sh 442; sh 444; sw 452; sw 588; sw 592; sb 577; sw 584; sw 868; sw 872; sw 876; sw 880; sw 884; sw 888; sw 844; sw 848; sw 852; sw 856; sw 860; sw 864; sw 820; sw 824; sw 828; sw 832; sw 836; sw 840) ending in jr ra.
// Member names come from the DWARF record for classENEMY_MAN,
// resolved through its base-class chain.

void classENEMY_MAN::init()
{
    mInit_set_enemy_num = 0;
    mWatch_enemy_num = 0;
    mAppend_set_enemy_num = 0;
    mAppend_set_enemy_cnt = 0;
    mWep_equip_enable_limit = -1;
    mArea_pl_kill_cnt = 0;
    mSuspicion = 0;
    mSuspicion_timer = 0;
    mSuspicion_max_bit = 0;
    mAlert_off_timer = 0;
    mAlert_off_timer_flag = 0;
    mAlert_off_req_flag = 0;
    mFull_damage_flag = 0;
    mDensity_check_flag = 0;
    mpDensity_work_adr = 0;
    mDensity_sample_buff_id = 0;
    mDensity_limit_num = 3;
    mPl_target_limit_num = 2;
    mPl_target_enable_num = mPl_target_limit_num;
    mDead_erase_time = 1800;
    mpErase_enemy = 0;
    mAttack_disable_timer = 0;
    mAttack_disable_next_timer = 0;
    mpAttack_permit_seq_adr = 0;
    mpGenerator_info = 0;
    mpSchedule = 0;
    mAppend_type = 0;
    mAppend_timer = 0;
    mSupply_cnt[0] = 0;
    mSupply_cnt[1] = 0;
    mSupply_cnt[2] = 0;
    mSupply_cnt[3] = 0;
    mSupply_cnt[4] = 0;
    mSupply_cnt[5] = 0;
    mAppend_rest_num[0] = 0;
    mAppend_rest_num[1] = 0;
    mAppend_rest_num[2] = 0;
    mAppend_rest_num[3] = 0;
    mAppend_rest_num[4] = 0;
    mAppend_rest_num[5] = 0;
    mAppend_num[0] = 0;
    mAppend_num[1] = 0;
    mAppend_num[2] = 0;
    mAppend_num[3] = 0;
    mAppend_num[4] = 0;
    mAppend_num[5] = 0;
}

#endif
