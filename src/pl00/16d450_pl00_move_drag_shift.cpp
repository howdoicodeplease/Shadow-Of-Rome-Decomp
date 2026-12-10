// Recovered from pl00.cpp: pl00_move_drag_shift at 0x16d450, 580 bytes.
// group3 clean C

#ifndef RECOVERED_PL00_MOVE_DRAG_SHIFT_CPP
#define RECOVERED_PL00_MOVE_DRAG_SHIFT_CPP

// pl00_move_drag_shift at 0x16d450, 580 bytes (pl00.cpp).
// The player shifts the body being dragged: drops both held weapons, plays
// the shift motion for the body's pose, then the follow-up pose motion.

class classOBJ_MODEL;
class classWEAPON {
public:
    void throw_param_set(int mode, classOBJ_MODEL *pObj);
};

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
    unsigned char _pad_a0[0x21c - 0xa0];
    classMOTION_SPLINE *mpMotion_spline;   // +0x21c
    unsigned char _pad_220[0x448 - 0x220];
    unsigned long m448;                    // +0x448
    unsigned char _pad_450[0x484 - 0x450];
    classCHARACTER *mpDrag;                // +0x484
    unsigned char _pad_488[0x51c - 0x488];
    classWEAPON *mpWeapon;                 // +0x51c
    classWEAPON *mpWeapon2;                // +0x520

    void com_wep_ex_motion_set(int no, int mode);
};

class classPLAYER : public classCHARACTER {
};

extern int DAT_005233a4;

void se_call(unsigned int id, unsigned int obj, float *pos, unsigned int a, signed char b, unsigned char c);

int pl00_move_drag_shift(classPLAYER *pPl)
{
    classCHARACTER *pDrag = pPl->mpDrag;

    DAT_005233a4 = 0;
    switch (pPl->mRno0) {
    case 0:
        pPl->com_wep_ex_motion_set(4, 0);
        switch (pDrag->m448 & 7) {
        case 0:
        case 3:
            pPl->mpMotion_spline->set(2619, 0x40040);
            break;
        case 1:
            pPl->mpMotion_spline->set(2634, 0x40040);
            break;
        case 2:
            pPl->mpMotion_spline->set(2616, 0x40040);
            break;
        }
        if (pPl->mpWeapon != 0) {
            pPl->mpWeapon->throw_param_set(3, 0);
        }
        if (pPl->mpWeapon2 != 0) {
            pPl->mpWeapon2->throw_param_set(4, 0);
        }
        se_call(0x1000050a, (unsigned int)pPl, pPl->mPos, 0, 0, 0);
        pPl->mRno0++;
    case 1:
        if (pPl->mpMotion_spline->end_check(0)) {
            switch (pPl->mpDrag->m448 & 7) {
            case 0:
                pPl->mpMotion_spline->set(2620, 64);
                break;
            case 1:
            case 3:
                pPl->mpMotion_spline->set(2743, 64);
                break;
            case 2:
                pPl->mpMotion_spline->set(2617, 64);
                break;
            }
            *(unsigned int *)&pPl->m14 = pPl->m14 + 0x900;
        }
        break;
    }
    pPl->mCondition |= 0x200001;
    return 0;
}

#endif
