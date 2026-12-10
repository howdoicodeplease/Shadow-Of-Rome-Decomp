// Recovered from pl10.cpp: pl10_move_drag_shift at 0x286890, 784 bytes.
// group2 clean C: pl00 drag siblings; motion0 assigned before mRno0 in the inner cases (shuffle)

// pl10_move_drag_shift at 0x286890, 784 bytes.
// Player 10 shifting a held body: turns to it, swings it around and plays
// the release motion.

#ifndef RECOVERED_PL10_MOVE_DRAG_SHIFT_CPP
#define RECOVERED_PL10_MOVE_DRAG_SHIFT_CPP

class classOBJ_MODEL;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int motion, unsigned int attr);
};

class classCHARACTER {
public:
    unsigned char m14_pad[0x14];
    unsigned char m14;                     // +0x14
    unsigned char _pad_15;
    unsigned char mRno0;                   // +0x16
    unsigned char mRno1;                   // +0x17
    unsigned char _pad_18[0x20 - 0x18];
    unsigned long mCondition;              // +0x20
    unsigned long m28;                     // +0x28
    unsigned long m30;                     // +0x30
    unsigned char _pad_38[0x90 - 0x38];
    float mPos[4];                         // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mRot_y;                          // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion_spline;   // +0x21c
    unsigned char _pad_220[0x28c - 0x220];
    unsigned int m28c;                     // +0x28c
    unsigned char _pad_290[0x484 - 0x290];
    classCHARACTER *mpHold;                // +0x484
    short mHold_count;                     // +0x488
    short mHold_count_max;                 // +0x48a
    unsigned char m48c;                    // +0x48c

    void hold_pos_move(classOBJ_MODEL *, float *, int, int, int, unsigned char);
};

class classPLAYER : public classCHARACTER {
};

extern int DAT_005233a4;
extern float DAT_00459ae0[];

int Dir_move(short *, short, short);
short Dir_get(float, float, float, float);
void Pl_wait_param_set(classPLAYER *, int);

unsigned int pl10_move_drag_shift(classPLAYER *pPl)
{
    classCHARACTER *pChar;
    unsigned int ret_flag;
    unsigned int motion0;
    unsigned int frame0;
    int flag;

    pChar = pPl->mpHold;
    ret_flag = 0;
    DAT_005233a4 = 32;
    switch (pPl->mRno0) {
    case 0:
        switch (pPl->mRno1) {
        case 0:
            motion0 = 91;
            if (pPl->m28 & 0x80) {
                frame0 = 30;
            } else {
                frame0 = 0;
            }
            pPl->mRno0++;
            break;
        case 1:
            motion0 = 90;
            frame0 = 0;
            pPl->mRno0 = 5;
            break;
        case 2:
            motion0 = 81;
            pPl->mRno0 = 5;
            frame0 = 0;
            break;
        }
        if (pChar && (pChar->m30 & 0x100000080)) {
            pChar->m48c = 1;
        }
        pPl->mpMotion_spline->set(motion0 | 0xa00 | (frame0 << 16), 0x40040);
        pPl->mHold_count = 0;
        pPl->mHold_count_max = 10;
        break;
    case 1:
        if (Dir_move(&pPl->mRot_y, Dir_get(pPl->mPos[0], pPl->mPos[2], pPl->mpHold->mPos[0], pPl->mpHold->mPos[2]), 160)) {
            break;
        }
        pPl->mRno0++;
    case 2:
        if (!pPl->mpMotion_spline->end_check(0)) {
            break;
        }
        pPl->mRno0++;
    case 3:
        flag = Dir_move(&pPl->mpHold->mRot_y, Dir_get(pPl->mPos[0], pPl->mPos[2], pPl->mpHold->mPos[0], pPl->mpHold->mPos[2]), 2048);
        if (++pPl->mHold_count > pPl->mHold_count_max) {
            pPl->mHold_count = pPl->mHold_count_max;
            if (!flag) {
                pPl->mpMotion_spline->set(87, 0x40000);
                pPl->mRno0++;
            }
        }
        pPl->mpHold->hold_pos_move((classOBJ_MODEL *)pPl, DAT_00459ae0, pPl->mHold_count_max, pPl->mHold_count, 255, 1);
        break;
    case 4:
    case 5:
        if (pPl->mpMotion_spline->end_check(0)) {
            if (pPl->mRno1 == 0) {
                *(unsigned int *)&pPl->m14 = pPl->m14 + 0x900;
            } else {
                Pl_wait_param_set(pPl, 0);
            }
            ret_flag = 1;
        }
        if (pPl->mRno0 == 5) {
            pPl->m28c |= 0x20;
        }
        break;
    }
    if (pPl->mRno0 < 5) {
        pPl->mCondition |= 0x100001;
    } else {
        pPl->mCondition |= 1;
    }
    return ret_flag;
}

#endif
