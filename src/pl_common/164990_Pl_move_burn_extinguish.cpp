// Recovered from pl_common.cpp: Pl_move_burn_extinguish at 0x164990, 780 bytes.
// big10 clean C

#ifndef RECOVERED_PL_MOVE_BURN_EXTINGUISH_CPP
#define RECOVERED_PL_MOVE_BURN_EXTINGUISH_CPP

// Pl_move_burn_extinguish  0x164990  (780 bytes)
// from pl_common.cpp.  The player rolls on the ground to put out a fire:
// button mashing shortens the burn, then the get-up motion, with a guard
// or a return to the step state at the end.

class classMOTION_SPLINE;

class classMOTION_BASE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);   // vtable +0xc
    virtual void set(unsigned int, unsigned int);    // vtable +0x10
};

class classWEAPON {
public:
    unsigned char _pad_0[0x4e8];
    unsigned long mAttr;            // +0x4e8
};

class classPLAYER {
public:
    unsigned char _pad_0[0x14];
    union {
        unsigned int mRno;
        unsigned char mRno0;
        unsigned char mRno_b[4];    // [2] = mRno2 (+0x16)
    };
    unsigned char _pad_18[0x30 - 0x18];
    unsigned long mFlag30;          // +0x30
    unsigned char _pad_38[0x21c - 0x38];
    classMOTION_BASE * mpMotion;    // +0x21c
    unsigned char _pad_220[0x270 - 0x220];
    union {
        int mTimer_i;
        short mTimer;               // +0x270
    };
    unsigned char _pad_274[0x448 - 0x274];
    unsigned long mGuard_attr;      // +0x448
    unsigned char _pad_450[0x4c9 - 0x450];
    unsigned char mGuard_flag;      // +0x4c9
    unsigned char _pad_4ca[0x4d8 - 0x4ca];
    short mBurn;                    // +0x4d8
    unsigned char _pad_4da[0x51c - 0x4da];
    classWEAPON *mpWep_rh;          // +0x51c
    classWEAPON *mpWep_lh;          // +0x520
    unsigned char _pad_524[0x665 - 0x524];
    unsigned char mBurn_flag;       // +0x665
    unsigned char _pad_666[0x7ec - 0x666];
    unsigned int mPad_on;           // +0x7ec
    unsigned char _pad_7f0[4];
    unsigned int mPad_trg;          // +0x7f4
    unsigned char guard_flag_get(void);
};

extern unsigned int DAT_005233a4;

unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);

static inline int guard_check(classPLAYER *pPl)
{
    classWEAPON *pWep_rh = pPl->mpWep_rh;
    classWEAPON *pWep_lh = pPl->mpWep_lh;

    if (pPl->mGuard_attr & 0xc0)
        return 0;
    if (pPl->mPad_on & 0x1000000) {
        if (!pWep_rh || (pWep_rh->mAttr & 0x400000000) || (pWep_lh && (pWep_lh->mAttr & 0x20000000)))
            return 1;
    }
    return 0;
}

unsigned int Pl_move_burn_extinguish(classPLAYER *pPl)
{
    unsigned int ret_flag = 0;

    DAT_005233a4 = 16;
    switch (pPl->mRno_b[2]) {
    case 0:
        pPl->mpMotion->set(2784, 64);
        pPl->mBurn_flag = 1;
        pPl->mRno_b[2]++;
    case 1:
        if (pPl->mPad_trg & 0x60000) {
            pPl->mBurn -= 3;
            pPl->mTimer_i = 30;
        } else if (pPl->mTimer) {
            pPl->mTimer--;
        }
        if (--pPl->mBurn < 0)
            pPl->mBurn = 0;
        if (frame_no_get((classMOTION_SPLINE *)pPl->mpMotion, 0) == 80 || pPl->mpMotion->end_check(0)) {
            if (!pPl->mBurn || !pPl->mTimer) {
                pPl->mpMotion->set(2679, 64);
                pPl->mRno_b[2]++;
            }
        }
        break;
    case 2:
        if (pPl->mBurn && (pPl->mPad_trg & 0x60000))
            pPl->mRno_b[2] = 0;
        if (pPl->mpMotion->end_check(0)) {
            pPl->mpMotion->set(381, 64);
            pPl->mRno_b[2]++;
        }
        break;
    case 3:
        if (pPl->mBurn) {
            if (pPl->mPad_trg & 0x60000)
                pPl->mRno_b[2] = 0;
        } else if (guard_check(pPl)) {
            pPl->mGuard_flag = pPl->guard_flag_get();
        }
        if (pPl->mpMotion->end_check(0)) {
            if (!(pPl->mGuard_attr & 0xc0))
                pPl->mRno = pPl->mRno0 + 0x600;
            else
                pPl->mRno = pPl->mRno0;
            ret_flag = 1;
        }
        break;
    }
    pPl->mFlag30 |= 8;
    return ret_flag;
}

#endif
