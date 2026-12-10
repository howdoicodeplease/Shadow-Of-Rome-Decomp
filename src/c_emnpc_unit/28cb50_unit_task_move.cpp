// Recovered from c_emnpc_unit.cpp: unit_task_move at 0x28cb50, 760 bytes.
// small clean C

// unit_task_move  0x28cb50  (760 bytes)
// Move task of a virtual (off-screen) unit: picks the walk speed from the
// task param type, sets the destination, starts a route search when the
// controller has a sharing class, then each frame heads for the next route
// point (or the destination's world-map position) and steps mVirtual_spd
// along mDir until the move-end check says stop.

#ifndef RECOVERED_UNIT_TASK_MOVE_CPP
#define RECOVERED_UNIT_TASK_MOVE_CPP

#include "include/vu0.h"

class classEM_SHARING;
class classWORLD_MAP;
struct WMAP_LOCAL_MAP_INFO;

struct EMC_TASK_PARAM {
    unsigned char _pad_0[20];
    unsigned char mType; // +0x14
    unsigned char mDst_type; // +0x15
    unsigned char _pad_16[2];
    int mDst0; // +0x18
    int mDst1; // +0x1c
    int mDst2; // +0x20
};

class classEMNPC_UNIT {
public:
    unsigned char _pad_0[68];
    int mArea_no; // +0x44
    unsigned char _pad_48[8];
    float mPos[4]; // +0x50
    short mDir; // +0x60
    unsigned char _pad_62[3130];
    float mVirtual_spd; // +0xc9c
    short mVirtual_mot_frame; // +0xca0
    short mVirtual_mot_cnt; // +0xca2
    signed char mVirtual_mot_flag; // +0xca4
};
class classEM_CONTROLLER {
public:
    unsigned char _pad_0[1584];
    unsigned char mTask_rno0; // +0x630
    unsigned char _pad_631[3];
    signed char mEmc_task_wait_flag; // +0x634
    unsigned char _pad_635[8];
    signed char mCtrl_env_chg_flag; // +0x63d
    unsigned char _pad_63e[10];
    classEM_SHARING *mpSharing_class; // +0x648
    unsigned char _pad_64c[1288];
    EMC_TASK_PARAM *mpCurrent_param; // +0xb54
    unsigned char _pad_b58[28];
    int mTask_dst_area_no; // +0xb74
};

extern unsigned char DAT_00526f20[];

extern "C" int com_task_dst_set(classEM_CONTROLLER *, int, int, int, int, int);
extern "C" int com_task_dst_pos_calc(classEM_CONTROLLER *, float *);
extern "C" int route_search_start(classEM_SHARING *, int, float *, int, float *);
extern "C" float Vu0_distance(float *, float *);
extern "C" int route_search(classEM_SHARING *, float *, int, float *, int, float *);
extern "C" short Dir_get(float, float, float, float);
extern "C" WMAP_LOCAL_MAP_INFO *world_pos_calc(classWORLD_MAP *, float *, int, float *);
extern "C" void Calc_vector(float (*)[4], int, float, float, float);
extern "C" int Emc_env_com_move_end_check(classEM_CONTROLLER *);

void unit_task_move(classEMNPC_UNIT *pUnit, classEM_CONTROLLER *pCtrl)
{
    EMC_TASK_PARAM *pParam;
    sceVu0FVECTOR dst_pos;

    pParam = pCtrl->mpCurrent_param;
    if (pCtrl->mCtrl_env_chg_flag) {
        pCtrl->mTask_rno0 = 0;
        pCtrl->mCtrl_env_chg_flag = 0;
    }
    switch (pCtrl->mTask_rno0) {
    case 0:
        switch (pCtrl->mpCurrent_param->mType) {
        case 0:
        case 2:
            pUnit->mVirtual_spd = 1.5f;
            break;
        case 1:
            pUnit->mVirtual_spd = 3.0f;
            break;
        case 3:
            pUnit->mVirtual_spd = -1.5f;
            break;
        case 4:
            pUnit->mVirtual_spd = -1.5f;
            break;
        }
        com_task_dst_set(pCtrl, pParam->mDst_type, pParam->mDst0, pParam->mDst1, pParam->mDst2, 0);
        pCtrl->mTask_rno0 = 1;
    case 1:
        switch (com_task_dst_pos_calc(pCtrl, dst_pos)) {
        case 0:
            pCtrl->mTask_rno0 = 4;
            return;
        case 1:
            pCtrl->mTask_rno0 = 2;
            if (pCtrl->mpSharing_class)
                route_search_start(pCtrl->mpSharing_class, pUnit->mArea_no, pUnit->mPos, pCtrl->mTask_dst_area_no, dst_pos);
            break;
        case 2:
            pCtrl->mTask_rno0 = 2;
            break;
        }
    case 2:
        switch (com_task_dst_pos_calc(pCtrl, dst_pos)) {
        case 0:
            pCtrl->mTask_rno0 = 4;
            return;
        case 1: {
            int area_no = pCtrl->mTask_dst_area_no;
            short dir;
            sceVu0FVECTOR now_pos;
            sceVu0FVECTOR next_pos;
            sceVu0FVECTOR vec;

            Vu0_distance(pUnit->mPos, dst_pos);
            if (pCtrl->mpSharing_class && route_search(pCtrl->mpSharing_class, next_pos, pUnit->mArea_no, pUnit->mPos, area_no, dst_pos) > 0) {
                dir = Dir_get(pUnit->mPos[0], pUnit->mPos[2], next_pos[0], next_pos[2]);
            } else {
                world_pos_calc((classWORLD_MAP *)DAT_00526f20, now_pos, pUnit->mArea_no, pUnit->mPos);
                world_pos_calc((classWORLD_MAP *)DAT_00526f20, next_pos, area_no, dst_pos);
                dir = Dir_get(now_pos[0], now_pos[2], next_pos[0], next_pos[2]);
            }
            pUnit->mDir = dir;
            Calc_vector((float (*)[4])vec, pUnit->mDir, 0.0f, 0.0f, pUnit->mVirtual_spd);
            sceVu0AddVector(pUnit->mPos, pUnit->mPos, vec);
        }
        case 2:
        default:
            if (!Emc_env_com_move_end_check(pCtrl))
                pCtrl->mTask_rno0 = 4;
            break;
        }
        break;
    case 4:
        pUnit->mVirtual_mot_frame = 0x82;
        pUnit->mVirtual_mot_cnt = 0x82;
        pUnit->mVirtual_mot_flag &= ~1;
        pCtrl->mEmc_task_wait_flag = 0;
        pCtrl->mTask_rno0 = 5;
        break;
    case 5:
        break;
    }
}

#endif
