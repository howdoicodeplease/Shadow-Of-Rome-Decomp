// Recovered from c_em_controller.cpp: com_task_dst_set at 0x234070, 1960 bytes.
// big10 clean C

// classEM_CONTROLLER::com_task_dst_set at 0x234070, 1960 bytes.
// Sets the enemy controller's task destination from dst_id: a target
// character, a fixed or given position, or an EMR route node.

#ifndef RECOVERED_COM_TASK_DST_SET_CPP
#define RECOVERED_COM_TASK_DST_SET_CPP

#include "include/vu0.h"

struct EMPLOT_EMR_NODE_WORK {
    unsigned char _pad_0[0xc];
    float mRange;                   // +0xc
    unsigned char _pad_10[0x10];
    sceVu0FVECTOR mPos;             // +0x20
};

struct EM_TARGET {
    unsigned char mType;            // +0x0
    unsigned char mKind;            // +0x1
    unsigned char _pad_2[0x42];
    int mArea_no;                   // +0x44
};

struct EM_OBJ_SUB {
    unsigned char _pad_0[0x10];
    float mRad;                     // +0x10
};

struct EM_OBJ {
    unsigned char _pad_0[0x280];
    signed char mFlag;              // +0x280
    unsigned char _pad_281[3];
    EM_OBJ_SUB * mpSub;             // +0x284
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x668];
    float mRad;                     // +0x668
    unsigned char _pad_66c[0x30];
    EM_TARGET * mpTarget0;          // +0x69c
    EM_TARGET * mpTarget1;          // +0x6a0
    EM_OBJ * mpObj;                 // +0x6a4
    unsigned char _pad_6a8[4];
    EM_TARGET * mpDamage_target;    // +0x6ac
    EM_TARGET * mpTouch_target;     // +0x6b0
    unsigned char _pad_6b4[0xc];
    sceVu0FVECTOR mPos_6c0;         // +0x6c0
    sceVu0FVECTOR mPos_6d0;         // +0x6d0
    EM_TARGET * mpTarget2;          // +0x6e0
    EM_TARGET * mpTarget3;          // +0x6e4
    unsigned char _pad_6e8[8];
    sceVu0FVECTOR mPos_6f0;         // +0x6f0
    float mRange_700;               // +0x700
    unsigned char _pad_704[0x11c];
    sceVu0FVECTOR mInit_pos;        // +0x820
    unsigned char _pad_830[2];
    short mInit_area_no;            // +0x832
    unsigned char _pad_834[0x32c];
    // +0xb60: a position, or (dst_type 3) a target pointer in word 1.
    sceVu0FVECTOR mTask_dst_pos;    // +0xb60
    unsigned char _pad_b70[2];
    signed char mTask_dst_id;       // +0xb72
    signed char mTask_dst_type;     // +0xb73
    int mTask_dst_area_no;          // +0xb74
    float mTask_stop_dist;          // +0xb78
    float mTask_stop_dist_org;      // +0xb7c
    float mTask_stop_range;         // +0xb80
    unsigned char _pad_b84[4];
    signed char mTask_stop_dist_type; // +0xb88
    signed char mTask_stop_reverse_flag; // +0xb89
    signed char mTask_dst_away_flag; // +0xb8a
    unsigned char _pad_b8b[5];
    EMPLOT_EMR_NODE_WORK * mpTask_dst_node; // +0xb90
    EMPLOT_EMR_NODE_WORK * mpTask_dst_node_prev; // +0xb94

    int com_task_dst_set(int dst_id, int arg0, int arg1, int arg2, int chg_flag);
    void com_task_stop_dist_calc_sub(void);
    void escape_point_set(void);
};

class classENEMY_PLOT {
public:
    EMPLOT_EMR_NODE_WORK * emr_node_get(int no, int sub);
    EMPLOT_EMR_NODE_WORK * emr_near_node_get(float * pos, int type);
    EMPLOT_EMR_NODE_WORK * emr_next_node_get(EMPLOT_EMR_NODE_WORK * pNode);
    EMPLOT_EMR_NODE_WORK * emr_nearest_node_get(float * pos);
};

extern classENEMY_PLOT DAT_00556a10;

float Emc_env_obj_rad_get(classEM_CONTROLLER * pCtrl);
int Emc_env_pos_get(classEM_CONTROLLER * pCtrl, float * pos);
int Emc_env_sub_type_get(classEM_CONTROLLER * pCtrl);

#define DST_X(p) (*(int *)&(p)->mTask_dst_pos[0])
#define DST_TGT(p) (*(EM_TARGET ***)&(p)->mTask_dst_pos[1])

static inline void task_dst_area_set(classEM_CONTROLLER * p)
{
    switch ((*DST_TGT(p))->mKind) {
    case 64:
    case 65:
    case 66:
    case 68:
    case 72:
        p->mTask_dst_area_no = (*DST_TGT(p))->mArea_no;
        break;
    default:
        p->mTask_dst_area_no = -1;
        break;
    }
}

static inline void task_dst_emr_node_set(classEM_CONTROLLER * p, EMPLOT_EMR_NODE_WORK * pNode)
{
    if (pNode != 0) {
        sceVu0CopyVector(p->mTask_dst_pos, pNode->mPos);
        p->mTask_stop_range = pNode->mRange;
    } else {
        p->mTask_stop_range = 10.0f;
    }
    p->mTask_dst_type = 1;
    p->mpTask_dst_node = pNode;
}

inline int tgt_exist(EM_TARGET *p)
{
    if (p != 0) return 1;
    return 0;
}

int classEM_CONTROLLER::com_task_dst_set(int dst_id, int arg0, int arg1, int arg2, int chg_flag)
{
    EMPLOT_EMR_NODE_WORK * pNode;
    sceVu0FVECTOR pos;
    int flag;

    DST_X(this) = 0;
    DST_TGT(this) = 0;
    mTask_stop_range = 10.0f;
    mTask_dst_away_flag = 0;
    mTask_stop_reverse_flag = 0;
    mTask_dst_id = dst_id;

    switch (dst_id) {
    case 0:
        mTask_dst_type = 0;
        break;
    case 1:
    case 10:
    case 12:
    case 14:
        switch (dst_id) {
        case 1:
            flag = tgt_exist(mpTarget0);
            break;
        case 12:
            flag = tgt_exist(mpTarget1);
            break;
        case 14:
            flag = tgt_exist(mpTarget3);
            break;
        default:
            flag = tgt_exist(mpTarget2);
            break;
        }
        if (flag != 0) {
        switch (dst_id) {
        case 1:
            DST_TGT(this) = &mpTarget0;
            break;
        case 12:
            DST_TGT(this) = &mpTarget1;
            break;
        case 14:
            DST_TGT(this) = &mpTarget3;
            break;
        default:
            DST_TGT(this) = &mpTarget2;
            break;
        }
        mTask_dst_type = 3;
        task_dst_area_set(this);
        } else {
            return 0;
        }
        mTask_stop_dist = -1.0f;
        mTask_stop_range = -1.0f;
        mTask_stop_dist_type = arg0;
        mTask_stop_dist_org = Vu0IntToFloat(arg1);
        switch (mTask_stop_dist_type) {
        case 19:
            mTask_stop_reverse_flag = 1;
        case 3:
            if (mTask_dst_away_flag == 0) {
                mTask_stop_range = Vu0IntToFloat(arg1);
            }
            break;
        case 4:
            mTask_dst_id = 6;
            mTask_stop_dist = Vu0IntToFloat(arg1);
            break;
        default:
            com_task_stop_dist_calc_sub();
            break;
        }
        break;
    case 2:
        if (mpObj != 0) {
        DST_TGT(this) = (EM_TARGET **)&mpObj;
        mTask_dst_type = 3;
        mTask_stop_range = mRad;
        if (mpObj->mFlag != 0 && mpObj->mpSub != 0) {
            mTask_stop_range = mpObj->mpSub->mRad;
            mTask_stop_range += 10.0f + Emc_env_obj_rad_get(this);
        }
        mTask_dst_area_no = -1;
        } else {
            return 0;
        }
        break;
    case 3:
        sceVu0CopyVector(mTask_dst_pos, mPos_6d0);
        mTask_dst_type = 1;
        mTask_stop_range = 100.0f;
        mTask_dst_area_no = -1;
        break;
    case 4:
        sceVu0CopyVector(mTask_dst_pos, mInit_pos);
        mTask_dst_area_no = mInit_area_no;
        mTask_dst_type = 1;
        mTask_stop_range = 10.0f;
        break;
    case 5:
        mTask_dst_pos[0] = arg0;
        mTask_dst_pos[1] = arg1;
        mTask_dst_pos[2] = arg2;
        mTask_dst_pos[3] = 1.0f;
        mTask_dst_type = 1;
        mTask_stop_range = 10.0f;
        break;
    case 6:
        if (chg_flag == 0) {
            mTask_stop_dist = Vu0IntToFloat(arg0);
        }
        mTask_dst_type = 4;
        break;
    case 7:
        if (mpDamage_target != 0) {
            DST_TGT(this) = &mpDamage_target;
            mTask_dst_type = 3;
            task_dst_area_set(this);
        } else {
            mTask_dst_type = 0;
        }
        break;
    case 8:
        if (mpTouch_target != 0) {
            DST_TGT(this) = &mpTouch_target;
            mTask_dst_type = 3;
            task_dst_area_set(this);
        } else {
            mTask_dst_type = 0;
        }
        break;
    case 9:
        escape_point_set();
        mTask_stop_dist_type = (signed char)arg0;
        mTask_stop_dist = Vu0IntToFloat(arg1);
        break;
    case 11:
        sceVu0CopyVector(mTask_dst_pos, mPos_6c0);
        mTask_dst_type = 1;
        mTask_stop_range = 50.0f;
        mTask_dst_area_no = -1;
        break;
    case 13:
        sceVu0CopyVector(mTask_dst_pos, mPos_6f0);
        mTask_dst_type = 1;
        mTask_stop_range = mRange_700;
        break;
    case 16:
        pNode = DAT_00556a10.emr_node_get(arg0, arg1);
        task_dst_emr_node_set(this, pNode);
        mpTask_dst_node_prev = 0;
        break;
    case 17:
        Emc_env_pos_get(this, pos);
        pNode = DAT_00556a10.emr_near_node_get(pos, arg0);
        task_dst_emr_node_set(this, pNode);
        mpTask_dst_node_prev = 0;
        break;
    case 18:
        Emc_env_pos_get(this, pos);
        pNode = DAT_00556a10.emr_near_node_get(pos, Emc_env_sub_type_get(this));
        task_dst_emr_node_set(this, pNode);
        mpTask_dst_node_prev = 0;
        break;
    case 19:
    case 20:
        if (mpTask_dst_node_prev != 0) {
            pNode = DAT_00556a10.emr_next_node_get(mpTask_dst_node_prev);
            if (pNode == 0) {
                pNode = mpTask_dst_node_prev;
            }
            task_dst_emr_node_set(this, pNode);
        } else {
            return 0;
        }
        break;
    case 21:
        Emc_env_pos_get(this, pos);
        pNode = DAT_00556a10.emr_nearest_node_get(pos);
        task_dst_emr_node_set(this, pNode);
        mpTask_dst_node_prev = 0;
        break;
    default:
        return 0;
    }
    return 1;
}

#endif
