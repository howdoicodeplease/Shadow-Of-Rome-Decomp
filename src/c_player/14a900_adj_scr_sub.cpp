// Recovered from c_player.cpp: adj_scr_sub at 0x14a900, 224 bytes.

// Recovered from c_player.cpp: classPLAYER::adj_scr_sub at 0x14a900, 224 bytes.
// Screen collision for the player: below jump state 4 it runs the cylinder
// wall adjustment (restoring the old position on flag 0x10000000) and moves
// the collision object; otherwise collision is skipped. A wall hit while
// jumping reverses the 0x244 speed, and a floor hit forces the damage state.

#ifndef RECOVERED_ADJ_SCR_SUB_CPP
#define RECOVERED_ADJ_SCR_SUB_CPP

#include "include/vu0.h"

class classADJ_OBJ {
public:
    void work_pos_set(void);
};

class classADJ_SCR {
public:
    void no_adj(void);
};

class classADJ_SCR_CYLINDER : public classADJ_SCR {
public:
    int wall_adj(int);
};

class classCHARACTER {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0;                // +0x14
    unsigned char mRno1;                // +0x15
    unsigned char mRno2;                // +0x16
    unsigned char mRno3;                // +0x17
    unsigned char _pad_18[0x90 - 0x18];
    sceVu0FVECTOR mPos;                 // +0x90
    sceVu0FVECTOR mOld_pos;             // +0xa0
    unsigned char _pad_b0[0x244 - 0xb0];
    float m244;                         // +0x244
    unsigned char _pad_248[0x280 - 0x248];
    classADJ_OBJ mAdj_obj;              // +0x280
    unsigned char _pad_281[0x3b0 - 0x281];
    classADJ_SCR_CYLINDER mAdj_scr;     // +0x3b0
    unsigned char _pad_3b1[0x4c4 - 0x3b1];
    int mScr_adj_flag;                  // +0x4c4
    signed char mJump_flag;             // +0x4c8

    int floor_hit_ctrl(void);
};

class classPLAYER : public classCHARACTER {
public:
    void adj_scr_sub(void);
};

void Pl_damage_result_check_sub(classPLAYER *, int);

void classPLAYER::adj_scr_sub(void)
{
    if (mJump_flag < 4) {
        mScr_adj_flag = mAdj_scr.wall_adj(0);
        if (mScr_adj_flag != 0) {
            if (mScr_adj_flag & 0x10000000) {
                sceVu0CopyVector(mPos, mOld_pos);
            }
            mAdj_obj.work_pos_set();
        }
    } else {
        mAdj_scr.no_adj();
    }
    if (mJump_flag == 1 && (mScr_adj_flag & 4)) {
        m244 = -m244;
    }
    if (floor_hit_ctrl()) {
        *(unsigned int *)&mRno0 = mRno0 + 0x01003d00;
        Pl_damage_result_check_sub(this, -1);
    }
}

#endif
