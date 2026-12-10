// Recovered from om44.cpp: om44_init at 0x3e2e90, 260 bytes.
// om44 init; PRNG macro

#ifndef RECOVERED_OM44_INIT_CPP
#define RECOVERED_OM44_INIT_CPP

// Recovered from om44.cpp: om44_init at 0x3e2e90, 260 bytes.
// Resets the routine numbers, picks a random spin rate and direction, and
// lights the object's fire unless mFree1 says it starts out.

#include "include/vu0.h"

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0; // +0x14
    unsigned char mRno1; // +0x15
    unsigned char mRno2; // +0x16
    unsigned char mRno3; // +0x17
    unsigned char _pad_18;
    unsigned char mFree1; // +0x19
};

struct OM44_FREE {
    unsigned char _pad_0[0x18];
    int rot_speed; // +0x18
};

class classOM : public classOBJ_MODEL {
public:
    unsigned char _pad_1a[0x270 - 0x1a];
    short mTimer0; // +0x270
    unsigned char _pad_272[0x780 - 0x272];
    OM44_FREE mFree; // +0x780
};

// Shared pseudo-random seed.

// Shared pseudo-random seed at 0x4ec270, stepped in place. It must be one
// assignment expression: separate statements put the xor result in
// a different register.
#define RAND_STEP() ((*(unsigned int *)0x4ec270) = \
    (((*(unsigned int *)0x4ec270) << 1) + ((*(unsigned int *)0x4ec270) >> 31) + 1) ^ 0x873ca9e5u)

unsigned int Set_Fire_ev(float * pos, classOBJ_MODEL * pObj, unsigned char mat_no, unsigned char wait, unsigned char seq, short z_ofs, unsigned short radius, unsigned char seq2, float y_ofs);
void Om44_SE_Controler(classOM * pOm, unsigned char rno);

void om44_init(classOM * pOm)
{
    OM44_FREE * pOf = &pOm->mFree;
    int init_rot;
    sceVu0FVECTOR ofs = {0.0f, 0.0f, 0.0f, 1.0f};

    pOm->mRno0 = 1;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pOm->mRno3 = 0;
    pOm->mTimer0 = 1;
    init_rot = (RAND_STEP() & 0x1f0000) + 0x800000;
    pOf->rot_speed = (RAND_STEP() & 1) ? init_rot : -init_rot;
    if (!pOm->mFree1) {
        Set_Fire_ev(ofs, pOm, 2, 2, 7, 0, 0x1000, 0, 0.0f);
    }
    Om44_SE_Controler(pOm, 0);
}

#endif
