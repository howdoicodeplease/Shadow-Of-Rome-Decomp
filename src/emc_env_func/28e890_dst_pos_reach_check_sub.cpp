// Recovered from emc_env_func.cpp: dst_pos_reach_check_sub at 0x28e890, 780 bytes.

// Recovered from em_controller (dst_pos_reach_check_sub at 0x28e890, 780 bytes).
// Says whether the controlled unit has reached dst_pos. It measures the XZ
// squared distance from the unit to the target and compares it with the
// squared stop distance (the task's stop distance plus a per-type margin).
// Type 0 needs the unit in the task's area. Type 1 with a destination object
// needs the unit and the object in the same indicate area, or on the same
// route area or floor. With the reverse flag set it returns whether the unit
// is still outside the stop distance. Type 1 with oc_flag also needs a clear
// line from the unit to the target.

#ifndef RECOVERED_DST_POS_REACH_CHECK_SUB_CPP
#define RECOVERED_DST_POS_REACH_CHECK_SUB_CPP

#include "include/vu0.h"

class classENEMY_PLOT;
class classWORLD_MAP;

struct EMPLOT_INDICATE_AREA_WORK {
    signed char mNo;                // +0x0
};

class classWORK_CORE {
public:
    unsigned char mFlag;            // +0x0
    unsigned char mType;            // +0x1
    unsigned char _pad_2[0x1e];
    unsigned long mFlag64_0;        // +0x20
    unsigned long mFlag64_1;        // +0x28
    unsigned char _pad_30[0x60];
    sceVu0FVECTOR mPos;             // +0x90
};

class classEMNPC_UNIT {
public:
    unsigned char _pad_0[0x44];
    int mArea_no;                   // +0x44
    unsigned char _pad_48[8];
    sceVu0FVECTOR mPos0;            // +0x50
    unsigned char _pad_60[0x30];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x73c - 0xa0];
    float mMove_dist;               // +0x73c
    unsigned char _pad_740[0xc70 - 0x740];
    sceVu0FVECTOR mPos1;            // +0xc70
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[1596];
    signed char mCtrl_env_type;     // +0x63c
    unsigned char _pad_63d[3];
    classEMNPC_UNIT *mpCtrl_env_class; // +0x640
    unsigned char _pad_644[1312];
    classWORK_CORE **mpTask_dst;    // +0xb64
    unsigned char _pad_b68[11];
    signed char mTask_dst_type;     // +0xb73
    int mTask_dst_area_no;          // +0xb74
    unsigned char _pad_b78[8];
    float mTask_stop_dist;          // +0xb80
    unsigned char _pad_b84[5];
    signed char mTask_stop_reverse_flag; // +0xb89
};

extern classENEMY_PLOT DAT_00556a10;
extern classWORLD_MAP DAT_00526f20;

extern "C" EMPLOT_INDICATE_AREA_WORK * indicate_area_check(classENEMY_PLOT *, float *, int, int);
extern "C" int local_route_area_get(classWORLD_MAP *, int, float *);
extern "C" int floor_same_check(classWORLD_MAP *, float *, float *);
extern "C" int Obstruct_check(classEMNPC_UNIT *, float *, float *, unsigned int);

extern "C" int dst_pos_reach_check_sub(classEM_CONTROLLER * pCtrl, float * dst_pos, int oc_flag)
{
    classEMNPC_UNIT * pUnit;
    EMPLOT_INDICATE_AREA_WORK * pIndicate0;
    EMPLOT_INDICATE_AREA_WORK * pIndicate1;
    sceVu0FVECTOR dst_pos2;
    float dist;
    float move_dist;
    float end_dist;
    classWORK_CORE * pObj;

    pUnit = pCtrl->mpCtrl_env_class;
    sceVu0CopyVector(dst_pos2, dst_pos);
    switch (pCtrl->mCtrl_env_type) {
    case 0:
        dist = (dst_pos[0] - pUnit->mPos0[0]) * (dst_pos[0] - pUnit->mPos0[0])
             + (dst_pos[2] - pUnit->mPos0[2]) * (dst_pos[2] - pUnit->mPos0[2]);
        move_dist = (pUnit->mPos1[0] - pUnit->mPos0[0]) * (pUnit->mPos1[0] - pUnit->mPos0[0])
                  + (pUnit->mPos1[2] - pUnit->mPos0[2]) * (pUnit->mPos1[2] - pUnit->mPos0[2]);
        if (pUnit->mArea_no != pCtrl->mTask_dst_area_no) {
            return 0;
        }
        break;
    case 1:
        switch (pCtrl->mTask_dst_type) {
        case 3:
            if (pCtrl->mpTask_dst == 0) break;
            pObj = *pCtrl->mpTask_dst;
            if (pObj == 0) break;
            switch (pObj->mType) {
            case 0:
            case 2:
            case 1:
                if ((pObj->mFlag & 4) && ((pObj->mFlag64_0 | pObj->mFlag64_1) & 0x20)) {
                    pIndicate0 = indicate_area_check(&DAT_00556a10, pUnit->mPos, 1, 2);
                    pIndicate1 = indicate_area_check(&DAT_00556a10, pObj->mPos, 1, 2);
                    if (pIndicate0 && pIndicate1 && pIndicate0->mNo == pIndicate1->mNo) {
                        return 1;
                    }
                }
            case 4:
                if (pObj->mFlag & 4) {
                    if (local_route_area_get(&DAT_00526f20, -1, pUnit->mPos) != local_route_area_get(&DAT_00526f20, -1, pObj->mPos)
                     && !floor_same_check(&DAT_00526f20, pUnit->mPos, pObj->mPos)) {
                        return 0;
                    }
                }
                break;
            }
            break;
        }
        dist = (dst_pos[0] - pUnit->mPos[0]) * (dst_pos[0] - pUnit->mPos[0])
             + (dst_pos[2] - pUnit->mPos[2]) * (dst_pos[2] - pUnit->mPos[2]);
        move_dist = pUnit->mMove_dist;
        break;
    default:
        move_dist = dist = 0.0f;
        break;
    }
    end_dist = pCtrl->mTask_stop_dist + move_dist;
    if (!(end_dist < 0.0f)) {
        if (0.0f == end_dist) {
            end_dist = move_dist;
        }
        if (pCtrl->mTask_stop_reverse_flag == 0) {
            if (dist <= end_dist * end_dist) {
                switch (pCtrl->mCtrl_env_type) {
                case 0:
                    return 1;
                case 1:
                    if (oc_flag == 0 || !Obstruct_check(pUnit, dst_pos2, pUnit->mPos, 5)) {
                        return 1;
                    }
                    break;
                }
            }
        } else if (!(dist <= end_dist * end_dist)) {
            return 1;
        }
    }
    return 0;
}

#endif
