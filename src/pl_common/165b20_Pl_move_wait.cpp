// Recovered from pl_common.cpp: Pl_move_wait at 0x165b20, 636 bytes.
// group3 clean C

#ifndef RECOVERED_PL_MOVE_WAIT_CPP
#define RECOVERED_PL_MOVE_WAIT_CPP

// Pl_move_wait at 0x165b20, 636 bytes (pl_common.cpp).
// The player's idle stance: picks the wait motion from the stance flags,
// the weapon and the remaining life.

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int motion, unsigned int attr);
};

class classWEAPON {
public:
    unsigned char _pad_0[0x4e8];
    unsigned long m4e8;                    // +0x4e8
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno0;                   // +0x16
    unsigned char m17;                     // +0x17
    unsigned char _pad_18[0x20 - 0x18];
    unsigned long mCondition;              // +0x20
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion_spline;   // +0x21c
    unsigned char _pad_220[0x380 - 0x220];
    short mLife_max;                       // +0x380
    short mLife;                           // +0x382
    unsigned char _pad_384[0x448 - 0x384];
    unsigned long m448;                    // +0x448
    unsigned char _pad_450[0x4ca - 0x450];
    signed char m4ca;                      // +0x4ca
    unsigned char _pad_4cb[0x4e0 - 0x4cb];
    unsigned char m4e0;                    // +0x4e0
    unsigned char m4e1;                    // +0x4e1
    unsigned char _pad_4e2[0x51c - 0x4e2];
    classWEAPON *mpWeapon;                 // +0x51c

    int com_wep_ex_motion_calc(int no);
    void com_wep_ex_motion_set(int no, int mode);
};

class classPLAYER : public classCHARACTER {
};

extern int DAT_005233a4;

int Pl_move_wait(classPLAYER *pPl)
{
    classWEAPON *pWep = pPl->mpWeapon;
    unsigned int mot;
    int k;

    DAT_005233a4 = 16;
    switch (pPl->mRno0) {
    case 0:
        switch (pPl->m448 & 0xc0) {
        default:
            if (pPl->m4ca != 0) {
                mot = 195;
                pPl->com_wep_ex_motion_set(pPl->com_wep_ex_motion_calc(0), 0);
            } else if (pPl->mLife < pPl->mLife_max * 3 / 10) {
                if (pWep == 0 || (pWep->m4e8 & 2) == 0 || (pWep->m4e8 & 0x4000000000000UL) != 0) {
                    mot = 212;
                    k = 0;
                } else {
                    mot = 168;
                    k = 1;
                }
                pPl->com_wep_ex_motion_set(pPl->com_wep_ex_motion_calc(k), 0);
            } else {
                mot = 0;
                pPl->com_wep_ex_motion_set(pPl->com_wep_ex_motion_calc(1), 0);
            }
            break;
        case 0x40:
            pPl->com_wep_ex_motion_set(pPl->com_wep_ex_motion_calc(0), 0);
            if (pPl->m4ca != 0) {
                mot = 195;
            } else {
                mot = 0;
            }
            break;
        case 0x80:
            pPl->com_wep_ex_motion_set(4, 234);
            if (pWep != 0 && (pWep->m4e8 & 0x40000000000000UL) != 0) {
                mot = 56;
            } else {
                mot = 0;
            }
            break;
        }
        if (pPl->m17 != 0) {
            pPl->mpMotion_spline->set(mot, 64);
        } else if (pPl->m4e1 != pPl->m4e0) {
            pPl->mpMotion_spline->set(mot | 0xa00, 64);
        } else {
            pPl->mpMotion_spline->set(mot | 0xa00, 80);
        }
        pPl->mRno0++;
        break;
    case 1:
        break;
    }
    pPl->mCondition |= 0x41;
    return 0;
}

#endif
