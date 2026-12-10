// Recovered from em40.cpp: em40_task_move at 0x33af40, 2260 bytes.
// fable2 clean C

// Recovered from em40.cpp: em40_task_move at 0x33af40, 2260 bytes.
// em40's version of Human_task_move: the move task state machine without the
// ladder and attack branches, using em40_move_approach_core.

#ifndef RECOVERED_EM40_TASK_MOVE_CPP
#define RECOVERED_EM40_TASK_MOVE_CPP

#include "include/vu0.h"

class classACT_ATR;
class classCHARACTER;
class classEMNPC_CORE;
class classEM_CTRLCODE;
class classEM_SHARING;
class classENEMY_PLOT;
class classWORLD_MAP;

class classMOTION_SPLINE {
public:
    virtual int vf0(int);
    virtual int end_check(int);
    virtual void mot_set(unsigned int, unsigned int);
};

struct EMC_TASK_PARAM {
    unsigned char pad0[20];
    unsigned char mType;        // +0x14
    unsigned char mDst_type;    // +0x15
    unsigned char pad16[2];
    int mDst0;                  // +0x18
    int mDst1;                  // +0x1c
    int mDst2;                  // +0x20
};

struct EMPLOT_INDICATE_AREA_WORK {
    signed char mNo;            // +0x0
    unsigned char pad1;
    unsigned char mType;        // +0x2
    unsigned char pad3[3];
    short mDir;                 // +0x6
    unsigned int mAttr;         // +0x8
    unsigned char padc[4];
    sceVu0FVECTOR mPos;         // +0x10
};

struct ACT_ATR_PARAM {
    unsigned char pad0[16];
    classCHARACTER *mpChar;     // +0x10
    unsigned char pad14[40];
    int mDir;                   // +0x3c
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[32];
    unsigned long mCondition; // +0x20
    unsigned char _pad_28[104];
    sceVu0FVECTOR mPos; // +0x90
    unsigned char _pad_a0[18];
    short mDir; // +0xb2
    unsigned char _pad_b4[360];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[681];
    signed char mGuard_flag; // +0x4c9
    signed char mCarry_flag; // +0x4ca
    unsigned char _pad_4cb[189];
    ACT_ATR_PARAM *mpAct_atr_param; // +0x588
    unsigned char _pad_58c[152];
    signed char mCom_attack_rno0; // +0x624
    signed char mCom_attack_rno1; // +0x625
    signed char mCom_attack_rno2; // +0x626
    signed char mCom_attack_rno3; // +0x627
    unsigned char _pad_628[236];
    unsigned int mCtrl_attr2; // +0x714
    unsigned char _pad_718[56];
    short mNeck_adj_flag; // +0x750
    unsigned char _pad_752[35];
    signed char mHead_move_mask_flag; // +0x775
    unsigned char _pad_776[682];
    int mPlay_mot_no; // +0xa20
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[1584];
    unsigned char mTask_rno0; // +0x630
    unsigned char mTask_rno1; // +0x631
    unsigned char _pad_632[2];
    signed char mEmc_task_wait_flag; // +0x634
    unsigned char _pad_635[8];
    signed char mCtrl_env_chg_flag; // +0x63d
    unsigned char _pad_63e[10];
    classEM_SHARING *mpSharing_class; // +0x648
    unsigned char _pad_64c[24];
    short mRot_spd_slow; // +0x664
    short mRot_spd_fast; // +0x666
    unsigned char _pad_668[156];
    unsigned short mTarget_set_flag; // +0x704
    unsigned char _pad_706[2];
    unsigned short mTarget_lock_flag; // +0x708
    unsigned char _pad_70a[264];
    signed char mArrow_use_flag; // +0x812
    unsigned char _pad_813[833];
    EMC_TASK_PARAM *mpCurrent_param; // +0xb54
    unsigned char _pad_b58[26];
    signed char mTask_dst_id; // +0xb72
    unsigned char _pad_b73[1];
    int mTask_dst_area_no; // +0xb74
    unsigned char _pad_b78[18];
    signed char mTask_dst_away_flag; // +0xb8a
    unsigned char _pad_b8b[1];
    short mTask_move_adj_dir; // +0xb8c
    signed char mMove_task_result; // +0xb8e
    signed char mMove_task_continue_flag; // +0xb8f
    unsigned char _pad_b90[8];
    EMPLOT_INDICATE_AREA_WORK *mpIndicate; // +0xb98
    short mQuick_turn_dir; // +0xb9c
    short mQuick_turn_dir_spd; // +0xb9e
};

extern int DAT_00556a10 __attribute__((section(".data")));
extern int DAT_004e8080 __attribute__((section(".data")));

extern "C" {
int Human_wep_hand_check(classEMNPC_EX *, classEM_CONTROLLER *);
void Human_wep_hand_init(classEMNPC_EX *, classEM_CONTROLLER *, int);
int com_task_dst_set(classEM_CONTROLLER *, unsigned char, int, int, int, int);
int Human_move_end_check(classEMNPC_EX *, classEM_CONTROLLER *);
void Human_move_type_set(classEMNPC_EX *, classEM_CONTROLLER *);
int com_task_dst_pos_calc(classEM_CONTROLLER *, float *);
int Human_dst_away_check(classEMNPC_EX *, classEM_CONTROLLER *, float *, float *);
int Human_move_approach_core_init(classEMNPC_EX *, classEM_CONTROLLER *, float *, int);
short Dir_get(float, float, float, float);
int Dir_ck(short, short, short);
EMPLOT_INDICATE_AREA_WORK *indicate_area_check(classENEMY_PLOT *, float *, int);
void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);
int Dir_diff_get(int, int);
unsigned int frame_no_max_get(classMOTION_SPLINE *, unsigned int);
void thread_mask(classEM_CONTROLLER *, int);
void thread_all_suspend(classEM_CONTROLLER *);
int em40_move_approach_core(classEMNPC_EX *, classEM_CONTROLLER *, float *, int, float *);
ACT_ATR_PARAM *act_atr_check(classACT_ATR *, float *, unsigned char, unsigned char, short, unsigned int);
int check_execute(classCHARACTER *, classEMNPC_EX *, unsigned char, unsigned char, unsigned short);
int neck_dir_calc(classEMNPC_EX *, int);
void sensor_suspend(classEM_CONTROLLER *);
classCHARACTER *Ladder_user_check(ACT_ATR_PARAM *);
int Human_move_rot_spd_get(classEMNPC_EX *, classEM_CONTROLLER *);
int Dir_move(short *, short, short);
void thread_unmask(classEM_CONTROLLER *, int);
void run_thread_signal(classEM_CONTROLLER *);
int Human_wep_action_move(classEMNPC_EX *, classEM_CONTROLLER *);
void motion_adj_neck_dir(classEMNPC_EX *, int);
}

#define PLOT ((classENEMY_PLOT *)&DAT_00556a10)
#define ABS(x) ((x) < 0 ? -(x) : (x))

static inline int task_wait_check(classEM_CONTROLLER *pCtrl)
{
    if (pCtrl->mEmc_task_wait_flag) {
        return 1;
    }
    return 0;
}

void em40_task_move(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    EMC_TASK_PARAM *pParam;
    short tdir;
    EMPLOT_INDICATE_AREA_WORK *pIndicate;
    ACT_ATR_PARAM *pAct_atr_param;
    sceVu0FVECTOR dst_pos;
    sceVu0FVECTOR now_dst;
    int type;

    pParam = pCtrl->mpCurrent_param;
    if (pCtrl->mCtrl_env_chg_flag) {
        pCtrl->mTask_rno0 = 0;
        pCtrl->mCtrl_env_chg_flag = 0;
    }
    switch (pCtrl->mTask_rno0) {
    case 0:
        if (!task_wait_check(pCtrl)) {
            return;
        }
        pEm->mPlay_mot_no = -1;
        pEm->mpAct_atr_param = 0;
        pEm->mGuard_flag = 0;
        pCtrl->mTask_rno0 = 1;
    case 1:
        type = Human_wep_hand_check(pEm, pCtrl);
        if (type) {
            Human_wep_hand_init(pEm, pCtrl, type - 1);
            pCtrl->mTask_rno0 = 40;
            break;
        }
        pCtrl->mArrow_use_flag = 0;
        if (!com_task_dst_set(pCtrl, pParam->mDst_type, pParam->mDst0, pParam->mDst1, pParam->mDst2, 0)) {
            pCtrl->mMove_task_result = 1;
            pCtrl->mTask_rno0 = 5;
            break;
        }
        pCtrl->mTask_rno0 = 2;
        if (!Human_move_end_check(pEm, pCtrl)) {
            pCtrl->mMove_task_result = 2;
            pCtrl->mTask_rno0 = 5;
            break;
        }
        pCtrl->mMove_task_result = 0;
        Human_move_type_set(pEm, pCtrl);
    case 2:
        switch (com_task_dst_pos_calc(pCtrl, dst_pos)) {
        case 0:
            pCtrl->mMove_task_result = 1;
            pCtrl->mTask_rno0 = 5;
            return;
        case 1:
            pCtrl->mTask_rno0 = 3;
            Human_dst_away_check(pEm, pCtrl, dst_pos, dst_pos);
            Human_move_approach_core_init(pEm, pCtrl, dst_pos, pCtrl->mTask_dst_area_no);
            if (pCtrl->mTask_dst_id == 9) {
                break;
            }
            tdir = Dir_get(pEm->mPos[0], pEm->mPos[2], dst_pos[0], dst_pos[2]);
            if (!Dir_ck(pEm->mDir + pCtrl->mTask_move_adj_dir, tdir, 1536)) {
                break;
            }
            if (pEm->mCarry_flag) {
                break;
            }
            if (indicate_area_check(PLOT, pEm->mPos, 2)) {
                break;
            }
            if (pEm->mCtrl_attr2 & 8) {
                break;
            }
            Human_motion_set(pEm, 6, 10, 64);
            tdir = Dir_diff_get(pEm->mDir, tdir) & 0xfff;
            pCtrl->mQuick_turn_dir_spd = ABS(tdir / frame_no_max_get(pEm->mpMotion_spline, 0));
            pCtrl->mQuick_turn_dir = pEm->mDir;
            pEm->mNeck_adj_flag = 1;
            pCtrl->mTask_rno0 = 4;
            return;
        case 2:
            Human_dst_away_check(pEm, pCtrl, dst_pos, dst_pos);
            pCtrl->mTask_rno0 = 3;
        }
    case 3:
        if (pCtrl->mTarget_set_flag & pCtrl->mTarget_lock_flag) {
            if (!com_task_dst_set(pCtrl, pParam->mDst_type, pParam->mDst0, pParam->mDst1, pParam->mDst2, 1)) {
                pCtrl->mMove_task_result = 1;
                pCtrl->mTask_rno0 = 5;
                return;
            }
        }
        switch (com_task_dst_pos_calc(pCtrl, dst_pos)) {
        case 0:
            pCtrl->mMove_task_result = 1;
            pCtrl->mTask_rno0 = 5;
            return;
        case 1:
            pIndicate = indicate_area_check(PLOT, pEm->mPos, 2);
            if (pIndicate) {
                switch (pIndicate->mType) {
                case 0:
                case 1:
                    pCtrl->mpIndicate = pIndicate;
                    pCtrl->mTask_rno0 = 30;
                    if (pIndicate->mAttr & 1) {
                        thread_mask(pCtrl, 0);
                        thread_all_suspend(pCtrl);
                    }
                }
            }
            Human_dst_away_check(pEm, pCtrl, dst_pos, dst_pos);
            if (em40_move_approach_core(pEm, pCtrl, dst_pos, pCtrl->mTask_dst_area_no, now_dst)) {
                pCtrl->mMove_task_result = 1;
                pCtrl->mTask_rno0 = 5;
                break;
            }
            if ((pAct_atr_param = act_atr_check((classACT_ATR *)&DAT_004e8080, pEm->mPos, 8, 0, pEm->mDir, 0)) != 0) {
                if (pEm->mpAct_atr_param == 0) {
                    switch (check_execute(pAct_atr_param->mpChar, pEm, 4, 1, 0) <= 0) {
                    case 0:
                        pAct_atr_param = 0;
                        break;
                    case 1:
                        break;
                    default:
                        pCtrl->mTask_rno0 = 5;
                        return;
                    }
                    pEm->mpAct_atr_param = pAct_atr_param;
                }
            } else {
                pEm->mpAct_atr_param = 0;
            }
            break;
        case 2:
            Human_dst_away_check(pEm, pCtrl, dst_pos, dst_pos);
            break;
        }
        pEm->mCondition |= 2;
        switch (Human_move_end_check(pEm, pCtrl)) {
        case 0:
            Human_motion_set(pEm, 0, 10, 80);
            pCtrl->mMove_task_continue_flag = 0;
            pCtrl->mMove_task_result = 2;
            pCtrl->mTask_rno0 = 5;
            break;
        case 2:
            pCtrl->mTask_rno0 = 2;
            break;
        }
        break;
    case 4:
        pEm->mCondition |= 1;
        pEm->mHead_move_mask_flag = 1;
        if (!(pEm->mCtrl_attr2 & 0x10)) {
            pCtrl->mQuick_turn_dir += pCtrl->mQuick_turn_dir_spd;
            pEm->mDir += (short)(pCtrl->mQuick_turn_dir - (short)neck_dir_calc(pEm, -1));
        }
        if (pEm->mpMotion_spline->end_check(0)) {
            Human_move_type_set(pEm, pCtrl);
            pCtrl->mTask_rno0 = 2;
        }
        break;
    case 5:
        pEm->mCondition |= 1;
        Human_motion_set(pEm, 0, 10, 80);
        pCtrl->mEmc_task_wait_flag = 0;
        pCtrl->mTask_rno0 = 6;
        break;
    case 6:
        break;
    case 10:
        break;
    case 11:
        break;
    case 12:
        break;
    case 13:
        break;
    case 14:
        break;
    case 20:
        pEm->mCondition |= 1;
        sensor_suspend(pCtrl);
        Human_motion_set(pEm, 0, 10, 80);
        pCtrl->mTask_rno0 = 21;
    case 21:
        pEm->mCondition |= 1;
        if (!Ladder_user_check(pEm->mpAct_atr_param)) {
            Human_move_type_set(pEm, pCtrl);
            pCtrl->mTask_rno0 = 3;
        }
        switch (Human_move_end_check(pEm, pCtrl)) {
        case 0:
            pCtrl->mMove_task_result = 2;
            pCtrl->mTask_rno0 = 5;
            break;
        case 2:
            pCtrl->mTask_rno0 = 2;
            break;
        }
        break;
    case 30:
        pEm->mCondition |= 2;
        Dir_move(&pEm->mDir, pCtrl->mpIndicate->mDir, Human_move_rot_spd_get(pEm, pCtrl));
        pIndicate = indicate_area_check(PLOT, pEm->mPos, 2);
        switch (pCtrl->mpIndicate->mType) {
        case 0:
            if (pIndicate == 0 || pIndicate->mType != 0) {
                pCtrl->mpIndicate = 0;
                pCtrl->mTask_rno0 = 2;
                return;
            }
            break;
        case 1:
            if (pIndicate && pIndicate->mType == 2) {
                if (pCtrl->mpIndicate->mAttr & 1) {
                    thread_unmask(pCtrl, 0);
                    run_thread_signal(pCtrl);
                }
                pCtrl->mpIndicate = 0;
                pCtrl->mTask_rno0 = 2;
                return;
            }
            break;
        }
        if (!(pCtrl->mpIndicate->mAttr & 1)) {
            switch (Human_move_end_check(pEm, pCtrl)) {
            case 0:
                pCtrl->mMove_task_result = 2;
                pCtrl->mTask_rno0 = 5;
                break;
            case 2:
                pCtrl->mTask_rno0 = 2;
                break;
            }
        }
        break;
    case 40:
        if (Human_wep_action_move(pEm, pCtrl)) {
            pCtrl->mTask_rno0 = 0;
        }
        break;
    case 50:
        if (pEm->mpMotion_spline->end_check(0)) {
            pEm->mNeck_adj_flag = 1;
            motion_adj_neck_dir(pEm, 10);
            pEm->mpMotion_spline->mot_set(0x10502, 64);
            pCtrl->mTask_rno0 = 3;
        }
        break;
    case 51:
        break;
    }
}

#endif
