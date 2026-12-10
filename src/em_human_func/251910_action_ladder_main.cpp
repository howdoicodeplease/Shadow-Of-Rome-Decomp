// Recovered from em_human_func.cpp: action_ladder_main at 0x251910, 4728 bytes.
// big10 clean C

// action_ladder_main at 0x251910, 4728 bytes.

#ifndef RECOVERED_ACTION_LADDER_MAIN_CPP
#define RECOVERED_ACTION_LADDER_MAIN_CPP

#include "include/vu0.h"

class classACT_ATR;
class classADJ_SCR;
class classCHARACTER;
class classPLAYER;
class classEM_CONTROLLER;
class classEM_CTRLCODE;
struct ACT_ATR_PARAM;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int);
    virtual void motion_set(unsigned int, int);
    char pad0[0x34 - 4];
    unsigned int mFlag;             // +0x34
};

struct LADDER {
    char pad0[0x30];
    sceVu0FVECTOR mPos;             // +0x30 (w holds the direction)
};

class EM_FOOT_EFC_WORK {
public:
    signed char be_flag;
    unsigned char jnt_no;
    signed char effect_id;
    signed char effect_type;
    int se_no;
    unsigned char _pad_8[8];
    float offset[4];
};

class classEMNPC_CORE {
public:
    unsigned char mFlag0;           // +0x0
    char pad0[0x588 - 1];
    LADDER *mpLadder;               // +0x588
    char pad1[0x777 - 0x58c];
    signed char mSelf_fall_req_flag; // +0x777
    char pad2[0x7d3 - 0x778];
    signed char mLadder_back_flag;  // +0x7d3
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST *next;
    classEMNPC_CORE *pChar;
};

class classWORK_MAN {
public:
    WORK_MAN_LIST *mpList[16];
};

class classEMNPC_EX {
public:
    unsigned char mFlag0;           // +0x0
    unsigned char mGroup;           // +0x1
    unsigned char mId;              // +0x2
    char pad0[0x20 - 3];
    unsigned long mCondition;       // +0x20
    char pad1[0x90 - 0x28];
    sceVu0FVECTOR mPos;             // +0x90
    char pad2[0xb2 - 0xa0];
    short mB2;                      // +0xb2
    char pad3[0xe0 - 0xb4];
    float (*mpMtx)[4][4];           // +0xe0
    char pad4[0x21c - 0xe4];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    char pad5[0x270 - 0x220];
    short mTimer0;                  // +0x270
    char pad6[0x3b0 - 0x272];
    char mAdj[0x448 - 0x3b0];       // +0x3b0
    unsigned long mAttribute;       // +0x448
    char pad7[0x4c8 - 0x450];
    signed char mJump_flag;         // +0x4c8
    signed char mGuard_flag;        // +0x4c9
    char pad8[0x588 - 0x4ca];
    LADDER *mpLadder;               // +0x588
    char pad9[0x610 - 0x58c];
    sceVu0FVECTOR mLadder_pos;      // +0x610
    char pad10[0x624 - 0x620];
    signed char mCom_attack_rno0;   // +0x624
    signed char mCom_attack_rno1;   // +0x625
    signed char mCom_attack_rno2;   // +0x626
    char pad11[0x777 - 0x627];
    signed char mSelf_fall_req_flag; // +0x777
    char pad12[0x7d2 - 0x778];
    signed char mLadder_end_flag;   // +0x7d2
    signed char mLadder_back_flag;  // +0x7d3
    char pad13[0x920 - 0x7d4];
    EM_FOOT_EFC_WORK mFoot_efc[4];  // +0x920
    char pad14[0xa24 - 0x9a0];
    int mLadder_mot_id;             // +0xa24
};

extern unsigned int DAT_004b1cb8 __attribute__((section(".sdata")));
extern sceVu0FVECTOR DAT_004590e0[];
extern classACT_ATR DAT_004e8080;
extern classPLAYER *DAT_004e6e60;
extern classWORK_MAN DAT_004e69e0;

#define track0 DAT_004b1cb8

extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" void move_sub_rotate_y(classMOTION_SPLINE *, short, unsigned int);
extern "C" void Vu0_make_matrix_Y(sceVu0FMATRIX, short);
extern "C" float rad_get(classADJ_SCR *, int);
extern "C" ACT_ATR_PARAM *act_atr_check(classACT_ATR *, float *, unsigned char, unsigned char, short, unsigned int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void se_call(unsigned int, classEMNPC_EX *, float *, unsigned int, signed char, unsigned char);
extern "C" unsigned int Set_foot_efc(float *, unsigned int, unsigned int);
extern "C" int ladder_obj_touch_check(classEMNPC_CORE *, classCHARACTER *, float);
extern "C" void ladder_fall_adjust(classCHARACTER *);
extern "C" void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);
extern "C" int Get_sndatr_id(unsigned char (*)[4], float *, float);
extern "C" void thread_unmask(classEM_CONTROLLER *, int);
extern "C" void run_thread_signal(classEM_CONTROLLER *);
extern "C" void run_thread_resume_flag_reset(classEM_CONTROLLER *);

#define FOOT_SE(no, se)                                                     \
    {                                                                       \
        pFoot = &pEm->mFoot_efc[no];                                        \
        sceVu0ApplyMatrix(pos, pEm->mpMtx[pFoot->jnt_no], pFoot->offset);   \
        se_call(((se) << 24) | 0xa0800, pEm, pos, 0, 0, 0);                 \
        Set_foot_efc(pos, 10, 1);                                           \
    }

#define FOOT_SE_ATR(no, se)                                                 \
    {                                                                       \
        pFoot = &pEm->mFoot_efc[no];                                        \
        sceVu0ApplyMatrix(pos, pEm->mpMtx[pFoot->jnt_no], pFoot->offset);   \
        Get_sndatr_id(sndatr, pos, 5.0f);                                   \
        se_call((sndatr[0][0] << 16) | ((se) << 24) | 0x800, pEm, pos, 0, 0, 0); \
        Set_foot_efc(pos, sndatr[0][0], 1);                                    \
    }

int action_ladder_main(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    WORK_MAN_LIST *pList;
    classEMNPC_CORE *pChar;
    classPLAYER *pPl;
    sceVu0FMATRIX m;
    sceVu0FVECTOR vec;
    int ret;
    unsigned int frame_no;
    sceVu0FVECTOR pos;
    unsigned char sndatr[4][4];
    unsigned short frame0;
    unsigned short frame1;
    unsigned char se_no;
    EM_FOOT_EFC_WORK *pFoot;
    unsigned char foot_tbl_no;
    int data;

    ret = 0;
    pPl = DAT_004e6e60;
    pEm->mGuard_flag = 0;
    switch (pEm->mCom_attack_rno0) {
    case 0:
        com_wep_ex_motion_set((classCHARACTER *)pEm, 4, pEm->mLadder_mot_id);
        if (!pEm->mCom_attack_rno1) {
            track0 = 0;
            pEm->mTimer0 = 0;
        } else {
            track0 = 4;
            pEm->mTimer0 = 1;
        }
        pEm->mpMotion_spline->motion_set(track0 << 28 | 0xb6, 64);
        pEm->mpMotion_spline->mFlag |= 8;
        pEm->mB2 = (*(int *)&pEm->mpLadder->mPos[3] + 2048) & 0xfff;
        move_sub_rotate_y(pEm->mpMotion_spline, 2048, 0);
        Vu0_make_matrix_Y(m, pEm->mB2);
        sceVu0ApplyMatrix(vec, m, DAT_004590e0[(int)(pEm->mAttribute & 7)]);
        sceVu0AddVector(pEm->mPos, pEm->mpLadder->mPos, vec);
        pEm->mPos[3] = 1.0f;
        if (pEm->mCom_attack_rno1) {
            vec[0] = vec[1] = vec[3] = 0.0f;
            vec[2] = -(5.0f + (69.0f + 2.0f * rad_get((classADJ_SCR *)pEm->mAdj, 0)));
            Vu0_make_matrix_Y(m, pEm->mB2);
            sceVu0ApplyMatrix(vec, m, vec);
            sceVu0AddVector(pEm->mLadder_pos, pEm->mPos, vec);
        }
        pEm->mJump_flag = 2;
        pEm->mLadder_end_flag = 0;
        pEm->mLadder_back_flag = 0;
        pEm->mCom_attack_rno0++;
        pEm->mCom_attack_rno2 = 0;
    case 1:
        if (pEm->mCom_attack_rno1) {
            data = 1;
        } else {
            data = -1;
        }
        if (!pEm->mLadder_end_flag && pEm->mCom_attack_rno2) {
            if (data < 0 && act_atr_check(&DAT_004e8080, pEm->mPos, 2, 0, pEm->mB2, 2)) {
                pEm->mLadder_end_flag = -1;
            } else if (data > 0 && act_atr_check(&DAT_004e8080, pEm->mPos, 2, 1, pEm->mB2, 2)) {
                pEm->mLadder_end_flag = 1;
            }
        }
        if (pEm->mpMotion_spline->end_check(0)) {
            frame_add_set(pEm->mpMotion_spline, 0, 0);
            pEm->mTimer0 ^= 1;
            pEm->mCom_attack_rno0++;
            pEm->mCom_attack_rno2 = 1;
        } else {
            switch (track0 & 0xf) {
            case 0:
                frame_no = frame_no_get(pEm->mpMotion_spline, 0);
                if (pEm->mGroup == 1) {
                    frame0 = 33;
                    frame1 = 55;
                } else {
                    switch (pEm->mId) {
                    case 1: case 11: case 17: case 20: case 4: case 10: case 58:
                        frame0 = 32;
                        frame1 = 54;
                        break;
                    case 3: case 19:
                        frame0 = 75;
                        frame1 = 39;
                        break;
                    case 0: case 16: case 13:
                        frame0 = 76;
                        frame1 = 42;
                        break;
                    case 2: case 18:
                        frame0 = 37;
                        frame1 = 10;
                        break;
                    case 245:
                        frame0 = 78;
                        frame1 = 41;
                        break;
                    default:
                        frame1 = frame0 = 0xffff;
                        break;
                    }
                }
                if (frame_no == frame0) FOOT_SE(0, 3);
                if (frame_no == frame1) FOOT_SE(1, 4);
                break;
            case 1:
                frame_no = frame_no_get(pEm->mpMotion_spline, 0);
                if (pEm->mGroup == 1) {
                    frame0 = 57;
                    frame1 = 84;
                    foot_tbl_no = 0;
                    se_no = 3;
                } else {
                    switch (pEm->mId) {
                    case 1: case 11: case 17: case 20: case 4: case 10: case 58:
                        frame0 = 57;
                        frame1 = 84;
                        foot_tbl_no = 0;
                        se_no = 3;
                        break;
                    case 3: case 19:
                        frame0 = 81;
                        frame1 = 110;
                        foot_tbl_no = 1;
                        se_no = 4;
                        break;
                    case 0: case 16: case 13:
                        frame0 = 81;
                        frame1 = 110;
                        foot_tbl_no = 1;
                        se_no = 4;
                        break;
                    case 2: case 18:
                        frame0 = 42;
                        frame1 = 56;
                        foot_tbl_no = 1;
                        se_no = 4;
                        break;
                    case 245:
                        frame0 = 81;
                        frame1 = 110;
                        foot_tbl_no = 1;
                        se_no = 4;
                        break;
                    default:
                        frame1 = frame0 = 0xffff;
                        se_no = 0;
                        break;
                    }
                }
                if (track0 & 0x80) {
                    if (frame_no == frame0) FOOT_SE(foot_tbl_no, se_no);
                } else {
                    if (frame_no == frame1) FOOT_SE(foot_tbl_no, se_no);
                }
                break;
            case 2:
                frame_no = frame_no_get(pEm->mpMotion_spline, 0);
                if (pEm->mGroup == 1) {
                    frame0 = 87;
                    frame1 = 114;
                    foot_tbl_no = 1;
                    se_no = 4;
                } else {
                    switch (pEm->mId) {
                    case 1: case 11: case 17: case 20: case 4: case 10: case 58:
                        frame0 = 87;
                        frame1 = 114;
                        foot_tbl_no = 1;
                        se_no = 4;
                        break;
                    case 3: case 19:
                        frame0 = 113;
                        frame1 = 144;
                        foot_tbl_no = 0;
                        se_no = 3;
                        break;
                    case 0: case 16: case 13:
                        frame0 = 113;
                        frame1 = 142;
                        foot_tbl_no = 0;
                        se_no = 3;
                        break;
                    case 2: case 18:
                        frame0 = 63;
                        frame1 = 77;
                        foot_tbl_no = 0;
                        se_no = 3;
                        break;
                    case 245:
                        frame0 = 113;
                        frame1 = 141;
                        foot_tbl_no = 0;
                        se_no = 3;
                        break;
                    default:
                        frame1 = frame0 = 0xffff;
                        break;
                    }
                }
                if (track0 & 0x80) {
                    if (frame_no == frame0) FOOT_SE(foot_tbl_no, se_no);
                } else {
                    if (frame_no == frame1) FOOT_SE(foot_tbl_no, se_no);
                }
                break;
            }
        }
        if (!pEm->mCom_attack_rno2 && pEm->mCom_attack_rno1) {
            pEm->mLadder_pos[1] = pEm->mPos[1];
            pEm->mCondition |= 0x40000000000000;
        }
        if (data > 0) {
            if (ladder_obj_touch_check((classEMNPC_CORE *)pEm, (classCHARACTER *)pPl, 10.0f) < 0) {
                pEm->mSelf_fall_req_flag = 1;
            }
            if (!pEm->mSelf_fall_req_flag) {
                for (pList = DAT_004e69e0.mpList[2]; pList; pList = pList->next) {
                    pChar = pList->pChar;
                    if (!(pChar->mFlag0 & 8) && pChar != (classEMNPC_CORE *)pEm && pEm->mpLadder == pChar->mpLadder
                        && ladder_obj_touch_check((classEMNPC_CORE *)pEm, (classCHARACTER *)pPl, 10.0f) < 0
                        && !pChar->mLadder_back_flag) {
                        pEm->mSelf_fall_req_flag = 1;
                        break;
                    }
                }
            }
            if (!pEm->mSelf_fall_req_flag) {
                for (pList = DAT_004e69e0.mpList[1]; pList; pList = pList->next) {
                    pChar = pList->pChar;
                    if (!(pChar->mFlag0 & 8) && pChar != (classEMNPC_CORE *)pEm && pEm->mpLadder == pChar->mpLadder
                        && ladder_obj_touch_check((classEMNPC_CORE *)pEm, (classCHARACTER *)pPl, 10.0f) < 0
                        && !pChar->mLadder_back_flag) {
                        pEm->mSelf_fall_req_flag = 1;
                        break;
                    }
                }
            }
            if (pEm->mSelf_fall_req_flag) {
                ladder_fall_adjust((classCHARACTER *)pEm);
            }
        }
        break;
    case 2:
        if (!pEm->mCom_attack_rno1) {
            if (ladder_obj_touch_check((classEMNPC_CORE *)pEm, (classCHARACTER *)pPl, 10.0f) > 0) {
                pEm->mLadder_back_flag = 1;
            }
            if (!pEm->mLadder_back_flag) {
                for (pList = DAT_004e69e0.mpList[2]; pList; pList = pList->next) {
                    pChar = pList->pChar;
                    if (!(pChar->mFlag0 & 8) && pChar != (classEMNPC_CORE *)pEm && pEm->mpLadder == pChar->mpLadder
                        && ladder_obj_touch_check((classEMNPC_CORE *)pEm, (classCHARACTER *)pPl, 10.0f) > 0
                        && !pChar->mSelf_fall_req_flag) {
                        pEm->mLadder_back_flag = 1;
                        break;
                    }
                }
            }
            if (!pEm->mLadder_back_flag) {
                for (pList = DAT_004e69e0.mpList[1]; pList; pList = pList->next) {
                    pChar = pList->pChar;
                    if (!(pChar->mFlag0 & 8) && pChar != (classEMNPC_CORE *)pEm && pEm->mpLadder == pChar->mpLadder
                        && ladder_obj_touch_check((classEMNPC_CORE *)pEm, (classCHARACTER *)pPl, 10.0f) > 0
                        && !pChar->mSelf_fall_req_flag) {
                        pEm->mLadder_back_flag = 1;
                        break;
                    }
                }
            }
            if (pEm->mLadder_back_flag) {
                pEm->mCom_attack_rno1 = 1;
            }
        }
        if (pEm->mCom_attack_rno1) {
            data = 1;
        } else {
            data = -1;
        }
        if (data < 0 && (act_atr_check(&DAT_004e8080, pEm->mPos, 2, 0, pEm->mB2, 2) || pEm->mLadder_end_flag == -1)) {
            pEm->mpMotion_spline->motion_set(0x300000b6, 64);
            pEm->mpMotion_spline->mFlag |= 8;
            pEm->mCom_attack_rno0++;
            track0 = 3;
            vec[0] = vec[1] = vec[3] = 0.0f;
            vec[2] = -(5.0f + rad_get((classADJ_SCR *)pEm->mAdj, 0));
            Vu0_make_matrix_Y(m, pEm->mB2);
            sceVu0ApplyMatrix(vec, m, vec);
            sceVu0AddVector(pEm->mLadder_pos, pEm->mPos, vec);
        } else if (data > 0 && (act_atr_check(&DAT_004e8080, pEm->mPos, 2, 1, pEm->mB2, 2) || pEm->mLadder_end_flag == 1)) {
            pEm->mpMotion_spline->motion_set(0x0fff00b6, 192);
            pEm->mpMotion_spline->mFlag |= 8;
            pEm->mCom_attack_rno0++;
            track0 = 0;
        } else if (data > 0) {
            if (!pEm->mTimer0) {
                track0 = 1;
            } else {
                track0 = 2;
            }
            pEm->mpMotion_spline->motion_set(track0 << 28 | 0x0fff00b6, 192);
            pEm->mpMotion_spline->mFlag |= 8;
            pEm->mCom_attack_rno0--;
            track0 |= 0x80;
        } else {
            if (!pEm->mTimer0) {
                track0 = 2;
            } else {
                track0 = 1;
            }
            pEm->mpMotion_spline->motion_set(track0 << 28 | 0xb6, 64);
            pEm->mpMotion_spline->mFlag |= 8;
            pEm->mCom_attack_rno0--;
        }
        break;
    case 3:
        if (ladder_obj_touch_check((classEMNPC_CORE *)pEm, (classCHARACTER *)pPl, 10.0f) < 0) {
            pEm->mSelf_fall_req_flag = 1;
        }
        if (pEm->mpMotion_spline->end_check(0)) {
            if (!(pEm->mAttribute & 7) && !pEm->mCom_attack_rno1) {
                Human_motion_set(pEm, 5, 10, 64);
                pEm->mCom_attack_rno0 = 10;
            } else {
                pEm->mJump_flag = 0;
                frame_add_set(pEm->mpMotion_spline, 0, 0);
                pEm->mCom_attack_rno0 = 4;
            }
            break;
        }
        if (!pEm->mCom_attack_rno1) {
            pEm->mLadder_pos[1] = pEm->mPos[1];
            pEm->mCondition |= 0x40000000000000;
        }
        if (track0) break;
        frame_no = frame_no_get(pEm->mpMotion_spline, 0);
        if (pEm->mGroup == 1) {
            frame0 = 8;
            frame1 = 29;
        } else {
            switch (pEm->mId) {
            case 1: case 11: case 17: case 20: case 4: case 10: case 58:
                frame0 = 8;
                frame1 = 27;
                break;
            case 3: case 19:
                frame0 = 40;
                frame1 = 17;
                break;
            case 0: case 16: case 13:
                frame0 = 37;
                frame1 = 2;
                break;
            case 2: case 18:
                frame0 = 7;
                frame1 = 1;
                break;
            case 245:
                frame0 = 37;
                frame1 = 2;
                break;
            default:
                frame1 = frame0 = 0xffff;
                break;
            }
        }
        if (frame_no == frame0) FOOT_SE_ATR(0, 3);
        if (frame_no == frame1) FOOT_SE_ATR(1, 4);
        break;
    case 4:
        thread_unmask(pCtrl, 0);
        run_thread_signal(pCtrl);
        run_thread_resume_flag_reset(pCtrl);
        pEm->mCom_attack_rno0++;
        ret = 1;
        break;
    case 5:
        break;
    case 10:
        if (frame_no_get(pEm->mpMotion_spline, 0) >= 10) {
            pEm->mJump_flag = 0;
            frame_add_set(pEm->mpMotion_spline, 0, 0);
            pEm->mCom_attack_rno0 = 4;
        }
        break;
    }
    pEm->mCondition |= 0x20;
    if (!pEm->mCom_attack_rno1) {
        pEm->mCondition |= 0x100000000000000;
    }
    return ret;
}

#endif
