// Recovered from wep_opt.cpp: Wpcd_prog at 0x26b4b0, 240 bytes.
// group1 clean C

#ifndef RECOVERED_WPCD_PROG_CPP
#define RECOVERED_WPCD_PROG_CPP

// Recovered from wep_opt.cpp: Wpcd_prog at 0x26b4b0, 240 bytes.
// Weapon cd per-frame program: restarts its state when the hand state
// changes, plays motion 2 in hand state 2 (else 0) on entry, and runs the
// sub-program while dropped.

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mType;            // +0x002
    unsigned char _pad_3[0x15 - 0x3];
    unsigned char mRno1;            // +0x015
    unsigned char mRno2;            // +0x016
    unsigned char _pad_17;
    unsigned char mOld_mode;        // +0x018
    unsigned char mTimer;           // +0x019
    unsigned char _pad_1a[0x21c - 0x1a];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x397 - 0x220];
    signed char mMode;              // +0x397
};

void wpcd_prog_sub(classWEAPON *pWep);

static inline unsigned char wpcd_motion_no(classWEAPON *pWep)
{
    switch (pWep->mMode) {
    case 2:
        return 2;
    }
    return 0;
}

void Wpcd_prog(classWEAPON *pWep)
{
    unsigned char time = (pWep->mType == 0xcd) ? 10 : 60;

    if (pWep->mMode != pWep->mOld_mode) {
        pWep->mRno1 = 0;
        pWep->mRno2 = 0;
        pWep->mTimer = time;
    }
    switch (pWep->mRno1) {
    case 0:
        pWep->mRno1++;
        pWep->mpMotion->frame_add_set(wpcd_motion_no(pWep), 0);
        break;
    case 1:
        switch (pWep->mMode) {
        case 0:
            wpcd_prog_sub(pWep);
            break;
        }
        break;
    }
    pWep->mOld_mode = pWep->mMode;
}

#endif
