// Recovered from c_emnpc_core.cpp: adj_scr_sub at 0x24d5b0, 464 bytes.
// adj_scr_sub

#ifndef RECOVERED_ADJ_SCR_SUB_CPP
#define RECOVERED_ADJ_SCR_SUB_CPP

// Recovered from c_emnpc_core.cpp: classEMNPC_CORE::adj_scr_sub at
// 0x24d5b0, 464 bytes. Keeps an enemy or NPC out of the scenery. A pending
// request first sets the scenery check's old offset from the character's
// move. Unless the controller turns it off, it pushes the character out of
// walls (or turns the check off when the character's adjust flag or state
// says so), recording which sides were hit; during a jump a ceiling hit
// keeps the old height and a floor hit reverses the vertical speed. Then
// it checks for a fall: when there is no floor (or a fall was requested)
// and the character has a fall routine, it goes to the fall state. Last it
// stores the direction the character actually moved.

#include "include/vu0.h"

class classADJ_OBJ;
class classADJ_SCR;
class classADJ_SCR_CYLINDER;
class classCHARACTER;

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x15];
    unsigned char mRno1;           // +0x15
    unsigned char mRno2;           // +0x16
    unsigned char mRno3;           // +0x17
    unsigned char _pad_18[0x20 - 0x18];
    unsigned long mCondition;      // +0x20
    unsigned char _pad_28[0x30 - 0x28];
    unsigned long mCondition2;     // +0x30
    unsigned char _pad_38[0x90 - 0x38];
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char _pad_a0[0x240 - 0xa0];
    sceVu0FVECTOR mSpd;            // +0x240
    unsigned char _pad_250[0x280 - 0x250];
    unsigned char mAdj_obj[0x3b0 - 0x280]; // +0x280
    unsigned char mAdj_scr[0x24];  // +0x3b0
    unsigned int m3d4;             // +0x3d4
    unsigned char _pad_3d8[0x47c - 0x3d8];
    int m47c;                      // +0x47c
    int m480;                      // +0x480
    unsigned char _pad_484[0x4c4 - 0x484];
    int mScr_adj_flag;             // +0x4c4
    signed char mJump_flag;        // +0x4c8
    unsigned char _pad_4c9[0x67d - 0x4c9];
    signed char mAdj_scr_old_set_req; // +0x67d
    unsigned char _pad_67e[2];
    sceVu0FVECTOR mOld_pos;        // +0x680
    unsigned char _pad_690[0x6ac - 0x690];
    void * mpFall_func_adr;        // +0x6ac
    unsigned char _pad_6b0[0x710 - 0x6b0];
    unsigned int mCtrl_attr;       // +0x710
    unsigned char _pad_714[0x71e - 0x714];
    unsigned char mDie_flag;       // +0x71e
    unsigned char _pad_71f[0x730 - 0x71f];
    signed char mAdj_off_flag;     // +0x730
    unsigned char _pad_731[0x777 - 0x731];
    signed char mSelf_fall_req_flag; // +0x777
    unsigned char _pad_778[0x790 - 0x778];
    unsigned int m790;             // +0x790
    unsigned char _pad_794[0x7a0 - 0x794];
    sceVu0FVECTOR mMove_dir;       // +0x7a0
    unsigned char _pad_7b0[0x7cb - 0x7b0];
    signed char mFall_check_result; // +0x7cb
    void adj_scr_sub(void);
};

extern "C" void old_offset_set(classADJ_SCR *, float *, int);
extern "C" int wall_adj(classADJ_SCR_CYLINDER *, int);
extern "C" void work_pos_set(classADJ_OBJ *);
extern "C" void no_adj(classADJ_SCR *);
extern "C" int floor_hit_ctrl(classCHARACTER *);

void classEMNPC_CORE::adj_scr_sub(void)
{
    sceVu0FVECTOR pos_vec;
    sceVu0FVECTOR vec;

    if (mAdj_scr_old_set_req) {
        mAdj_scr_old_set_req = 0;
        sceVu0SubVector(vec, mOld_pos, mPos);
        old_offset_set((classADJ_SCR *)mAdj_scr, vec, 0);
    }
    if (mCtrl_attr & 4) {
        return;
    }
    sceVu0CopyVector(pos_vec, mPos);
    if (!(mAdj_off_flag & 2) && !(mCondition2 & 0x80)) {
        if (mCondition & 0x20) {
            mScr_adj_flag = wall_adj((classADJ_SCR_CYLINDER *)mAdj_scr, 32);
        } else {
            mScr_adj_flag = wall_adj((classADJ_SCR_CYLINDER *)mAdj_scr, 0);
        }
        if (mScr_adj_flag) {
            if (mScr_adj_flag & 0x40) {
                m790 = m3d4;
            }
            work_pos_set((classADJ_OBJ *)mAdj_obj);
        }
        if (mJump_flag == 1) {
            if (mScr_adj_flag & 0x10000000) {
                mPos[1] = pos_vec[1];
            }
            if (mScr_adj_flag & 4) {
                mSpd[1] = -mSpd[1];
            }
        }
    } else {
        no_adj((classADJ_SCR *)mAdj_scr);
        mScr_adj_flag = 0;
    }
    mFall_check_result = 0;
    if (!(mAdj_off_flag & 4)) {
        if (floor_hit_ctrl((classCHARACTER *)this) || mSelf_fall_req_flag) {
            if (mpFall_func_adr) {
                mRno1 = 6;
                mRno2 = 0;
                mRno3 = 0;
                mDie_flag = 3;
                m47c = 0;
                m480 = 0;
            }
            mFall_check_result = 1;
        }
    }
    sceVu0SubVector(mMove_dir, mPos, pos_vec);
    sceVu0Normalize(mMove_dir, mMove_dir);
}

#endif
