// Recovered from pl00.cpp: pl00_move_drag_walk at 0x16d6a0, 724 bytes.
// big10 clean C

// pl00_move_drag_walk at 0x16d6a0, 724 bytes (after pl00_move_drag_shift).

#ifndef RECOVERED_PL00_MOVE_DRAG_WALK_CPP
#define RECOVERED_PL00_MOVE_DRAG_WALK_CPP

// Player 00 walking while dragging a character: picks the drag-walk motion
// for the dragged body's pose, then keeps the held body at the hand and
// turns toward it (or back toward the drag direction when nobody is held).

#include "include/vu0.h"

class classOBJ_MODEL;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int motion, unsigned int attr);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x14];
    unsigned char m14;                     // +0x14
    unsigned char _pad_15;
    unsigned char mRno0;                   // +0x16
    unsigned char _pad_17[0x20 - 0x17];
    unsigned long mCondition;              // +0x20
    unsigned char _pad_28[0x90 - 0x28];
    float mPos[4];                         // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mRot_y;                          // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion_spline;   // +0x21c
    unsigned char _pad_220[0x448 - 0x220];
    unsigned long m448;                    // +0x448
    unsigned char _pad_450[0x484 - 0x450];
    classCHARACTER *mpDrag;                // +0x484
    short m488;                            // +0x488
    short m48a;                            // +0x48a
    unsigned char _pad_48c[0x4c0 - 0x48c];
    int m4c0;                              // +0x4c0
    unsigned char _pad_4c4[0x4c9 - 0x4c4];
    unsigned char m4c9;                    // +0x4c9
    unsigned char _pad_4ca[0x6bc - 0x4ca];
    short mDrag_dir;                       // +0x6bc

    int com_wep_ex_motion_calc(int);
    void com_wep_ex_motion_set(int no, int mode);
    void hold_pos_move(classOBJ_MODEL *, float *, int, int, int, unsigned char);
};

class classPLAYER : public classCHARACTER {
};

extern int DAT_005233a4;
extern float DAT_00437a00[3];

int Dir_diff_get(int, int);
void Dir_move(short *, short, short);
short Dir_get(float, float, float, float);

#define ABS(x) ((x) < 0 ? -(x) : (x))

int pl00_move_drag_walk(classPLAYER *pPl)
{
    classCHARACTER *pHold_char = pPl->mpDrag;
    sceVu0FVECTOR ofs;

    DAT_005233a4 = 0;
    switch (pPl->mRno0) {
    case 0:
        pPl->com_wep_ex_motion_set(pPl->com_wep_ex_motion_calc(0), 0);
        switch (pHold_char->m448 & 7) {
        case 0:
            pPl->mpMotion_spline->set(2721, 192);
            pPl->mRno0 += 2;
            break;
        case 1:
        case 3:
            pPl->mpMotion_spline->set(2641, 64);
            pPl->mRno0++;
            break;
        case 2:
            pPl->mpMotion_spline->set(2617, 80);
            pPl->mRno0++;
            break;
        }
        break;
    case 1:
    case 2:
        if (pHold_char->m488 > 0 && pHold_char->m4c0) {
            ofs[0] = -DAT_00437a00[0];
            ofs[1] = -DAT_00437a00[1];
            ofs[2] = -DAT_00437a00[2];
            ofs[3] = 1.0f;
            pPl->hold_pos_move((classOBJ_MODEL *)pHold_char, ofs, pHold_char->m48a, pHold_char->m488, 255, 1);
            Dir_move(&pPl->mRot_y, Dir_get(pPl->mPos[0], pPl->mPos[2], pHold_char->mPos[0], pHold_char->mPos[2]), 2048);
        } else if (pPl->mRno0 < 2) {
            Dir_move(&pPl->mRot_y, pPl->mDrag_dir - 2048, ABS(Dir_diff_get(pPl->mRot_y, pPl->mDrag_dir - 2048)) / 128);
        } else {
            Dir_move(&pPl->mRot_y, pPl->mDrag_dir - 2048, ABS(Dir_diff_get(pPl->mRot_y, pPl->mDrag_dir - 2048)) / 32);
        }
        break;
    }
    pPl->m4c9 = 3;
    pPl->mCondition |= 0x200002;
    return 0;
}

#endif
