// Recovered from em44.cpp: em44_move_normal at 0x29f940, 456 bytes.
// big10 clean C

// Recovered from em44.cpp: em44_move_normal at 0x29f940. Eases the
// sideways speed toward its target by 0.3 per frame, picks a walk or run
// motion from the forward speed and starts it at a random frame.

#ifndef RECOVERED_EM44_MOVE_NORMAL_CPP
#define RECOVERED_EM44_MOVE_NORMAL_CPP

#include "include/vu0.h"

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int no, int attr);
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x20];
    unsigned long mMove_flag;           // +0x20
    unsigned char _pad_28[0x214 - 0x28];
    classMOTION_SPLINE *mpMotion;       // +0x214
    unsigned char _pad_218[0x240 - 0x218];
    float mSpd;                         // +0x240
    float mRot_spd;                     // +0x244
    float mSpd_add;                     // +0x248
    float mSpd_x;                       // +0x24c
};

extern int DAT_004ec270;

unsigned int em44_move_normal(classEMNPC_EX *pEm)
{
    unsigned int motion0;
    unsigned int frame;
    float spd_x;
    float spd_z;

    spd_x = pEm->mSpd - pEm->mRot_spd * 1.5f;
    spd_z = pEm->mSpd_add + (pEm->mSpd < 0.0f ? -pEm->mSpd : pEm->mSpd);
    frame = (DAT_004ec270 = ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5) & 0xf;
    if (spd_x - pEm->mSpd_x > 0.0f) {
        pEm->mSpd_x += 0.3f;
        if (pEm->mSpd_x > spd_x) {
            pEm->mSpd_x = spd_x;
        }
    } else {
        pEm->mSpd_x -= 0.3f;
        if (pEm->mSpd_x < spd_x) {
            pEm->mSpd_x = spd_x;
        }
    }
    if (!spd_z) {
        motion0 = 0;
    } else if (spd_z < 5.0f) {
        motion0 = 1;
    } else if (spd_z < 10.0f) {
        motion0 = 2;
    } else if (spd_z < 20.0f) {
        float rot;
        motion0 = 4;
        rot = pEm->mRot_spd < 0.0f ? -pEm->mRot_spd : pEm->mRot_spd;
        // Both branches are empty in retail too; keeping them keeps the
        // c.eq/bc1t/b skeleton.
        if (0.0f == rot) {
        } else {
        }
    } else {
        motion0 = 7;
    }
    pEm->mpMotion->set(motion0 | 0xa00 | (frame << 16), 80);
    pEm->mMove_flag |= 8;
    return 0;
}

#endif
