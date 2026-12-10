// Recovered from c_em_controller.cpp: escape_point_set at 0x233bd0, 260 bytes.
// small thread: escape_point_set

#ifndef RECOVERED_ESCAPE_POINT_SET_CPP
#define RECOVERED_ESCAPE_POINT_SET_CPP

// classEM_CONTROLLER::escape_point_set  0x233bd0  (260 bytes)  from c_em_controller.cpp
// Picks where to run from the protect target: asks the world map for an
// escape point (the search is forced when neither arm can act or the
// target is mid attack). With no point, or no target, the task falls back
// to keeping away from the target itself.

#include "include/vu0.h"

struct OBJ_MODEL {
    unsigned char _pad_0[0x20];
    unsigned long mCondition; // +0x20
    unsigned char _pad_28[0x90 - 0x28];
    sceVu0FVECTOR mPos; // +0x90
};

class classWORLD_MAP {
public:
    int escape_point_calc(float *dst, float *pos, int area, float *except_pos, int except_area, float range, int except_ang, int flag);
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x640];
    OBJ_MODEL *mpChar; // +0x640
    unsigned char _pad_644[0x66c - 0x644];
    float mEscape_point_except_range; // +0x66c
    short mEscape_point_except_ang; // +0x670
    unsigned char _pad_672[0x69c - 0x672];
    OBJ_MODEL *mpProtect_target; // +0x69c
    unsigned char _pad_6a0[0xb60 - 0x6a0];
    float mTask_dst_pos[1]; // +0xb60
    void *mpTask_dst; // +0xb64
    unsigned char _pad_b68[11];
    signed char mTask_dst_type; // +0xb73
    int mTask_dst_area_no; // +0xb74
    unsigned char _pad_b78[8];
    float mTask_stop_range; // +0xb80
    unsigned char _pad_b84[6];
    signed char mTask_dst_away_flag; // +0xb8a
    void escape_point_set(void);
};

extern classWORLD_MAP DAT_00526f20;

int Emc_env_pos_get(classEM_CONTROLLER *, float *);
int Emc_env_arm_enable_check(classEM_CONTROLLER *, int);

void classEM_CONTROLLER::escape_point_set(void)
{
    sceVu0FVECTOR pos;
    int flag;

    flag = 0;
    Emc_env_pos_get(this, pos);
    if (mpProtect_target) {
        if (!Emc_env_arm_enable_check(this, 0) && !Emc_env_arm_enable_check(this, 1))
            flag = 1;
        if (mpChar && (mpChar->mCondition & 0x20000000000))
            flag = 1;
        if (DAT_00526f20.escape_point_calc(mTask_dst_pos, pos, -1, mpProtect_target->mPos, -1,
                                           mEscape_point_except_range, mEscape_point_except_ang, flag)) {
            mTask_dst_area_no = -1;
            mTask_stop_range = 5.0f;
            mTask_dst_type = 1;
            return;
        }
    }
    mTask_dst_away_flag = 1;
    mpTask_dst = &mpProtect_target;
    mTask_dst_area_no = -1;
    mTask_stop_range = 5.0f;
    mTask_dst_type = 3;
}

#endif
