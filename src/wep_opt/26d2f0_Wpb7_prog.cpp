// Recovered from wep_opt.cpp: Wpb7_prog at 0x26d2f0, 256 bytes.
// group1 clean C

#ifndef RECOVERED_WPB7_PROG_CPP
#define RECOVERED_WPB7_PROG_CPP

// Recovered from wep_opt.cpp: Wpb7_prog at 0x26d2f0, 256 bytes.
// Weapon b7 per-frame program: while held or falling it runs the matching
// sub-program; in hand state 2 it hides the weapon from frame 35 of motion
// 0x34 on, otherwise it stays visible.

class classMOTION_SPLINE {
public:
    unsigned int frame_no_get(unsigned int);
    unsigned int motion_no_get(unsigned int);
};

struct WEP_OWNER {
    unsigned char _pad_0[0x21c];
    classMOTION_SPLINE *mpMotion;  // +0x21c
};

class classWEAPON {
public:
    unsigned char _pad_0[6];
    unsigned short mDisp;          // +0x006
    unsigned char _pad_8[0x30 - 0x8];
    unsigned long mCondition;      // +0x030
    unsigned char _pad_38[0x384 - 0x38];
    WEP_OWNER *mpOwner;            // +0x384
    unsigned char _pad_388[0x397 - 0x388];
    signed char mMode;             // +0x397
    signed char m398;              // +0x398
    signed char mSub;              // +0x399
};

void wpb7_prog_hold(classWEAPON *pWep);
void wpb7_prog_fall(classWEAPON *pWep);

void Wpb7_prog(classWEAPON *pWep)
{
    if (pWep->mCondition & 0x1400000000) {
        return;
    }
    if (pWep->mMode == 11) {
        switch (pWep->mSub) {
        case 6:
            wpb7_prog_fall(pWep);
            break;
        case 8:
            wpb7_prog_hold(pWep);
            break;
        }
    } else if (pWep->mMode == 2) {
        if ((unsigned char)pWep->mpOwner->mpMotion->motion_no_get(0) == 0x34
            && pWep->mpOwner->mpMotion->frame_no_get(0) > 0x22) {
            pWep->mDisp &= ~2;
        } else {
            pWep->mDisp |= 2;
        }
    } else {
        pWep->mDisp |= 2;
    }
}

#endif
