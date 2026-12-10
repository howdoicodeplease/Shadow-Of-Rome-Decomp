// Recovered from om53.cpp: om53_dora_move at 0x3caa70, 992 bytes.
// group2: om53_dora_move, Vu0IntToFloat for the shake width

// Recovered from om53.cpp: om53_dora_move at 0x3caa70, 992 bytes.
// The four gongs of object 53: a gong that takes damage starts a 90-frame
// shake, flags the stand as struck, plays the gong sound and takes the hit
// attribute; every frame each gong is put back on its rest position and,
// while it shakes, jittered by a random amount that shrinks with the
// counter. Its hit stays off for the first ten frames of a shake.

#ifndef RECOVERED_OM53_DORA_MOVE_CPP
#define RECOVERED_OM53_DORA_MOVE_CPP

#include "include/vu0.h"

class classHIT;

struct HIT_WORK {
    unsigned char be_flag;          // +0x0
};

struct _JNT_WK {
    char pad0[0x30];
    sceVu0FVECTOR mTrans;           // +0x30
    char pad1[0xe0 - 0x40];
};

struct OM53_FREE {
    char pad0[0xa];
    unsigned char mHit;             // +0xa
    unsigned char mWait;            // +0xb
    unsigned char mSound;           // +0xc
    unsigned char mDora_no;         // +0xd
    char pad_e[2];
    unsigned char mShake[4];        // +0x10
};

class classOM {
public:
    char pad0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    char pad2[0xd0 - 0xa0];
    _JNT_WK *mpJnt;                 // +0xd0
    char pad3[0x430 - 0xd4];
    char mHit[0xc];                 // +0x430 (classHIT)
    char mLockon[0x780 - 0x43c];    // +0x43c (classLOCKON)
    OM53_FREE mFree;                // +0x780
    int damage_check(unsigned int id, unsigned int flag);
};

class classRANDOM {
public:
    unsigned int mt[624];
    unsigned int mti;
};

extern sceVu0FVECTOR DAT_00484fd0[];
extern classRANDOM DAT_00544840;

extern "C" HIT_WORK *get_hit_work_adr(classHIT *, int);
extern "C" void se_call(unsigned int, classOM *, float *, unsigned int, signed char, unsigned char);
extern "C" void Om_jnt_make_matrix(_JNT_WK *);
extern "C" void om53_hit_attr_get(classOM *);
extern "C" void next_table(classRANDOM *);

inline float rand_float(classRANDOM * pRnd)
{
    unsigned int y;

    if (pRnd->mti >= 624) {
        next_table(pRnd);
    }
    y = pRnd->mt[pRnd->mti++];
    y ^= y >> 11;
    y ^= (y << 7) & 0x9d2c5680;
    y ^= (y << 15) & 0xefc60000;
    y ^= y >> 18;
    return 2.3283064e-10f * y;
}

#define FRAND() rand_float(&DAT_00544840)

void om53_dora_move(classOM *pOm)
{
    OM53_FREE *pOf;
    _JNT_WK *pJnt;
    float width;
    float width_h;
    unsigned int i;

    pOf = &pOm->mFree;
    pOm->mFree.mDora_no = 0;
    for (i = 0; i < 4; i++) {
        pJnt = &pOm->mpJnt[i + 2];
        if (pOm->damage_check(i + 4, 1)) {
            pOf->mShake[i] = 90;
            pOf->mHit = 1;
            se_call(0x5530b00, pOm, pOm->mPos, 0, 0, 0);
            om53_hit_attr_get(pOm);
        }
        sceVu0CopyVector(pJnt->mTrans, DAT_00484fd0[i]);
        if (pOf->mShake[i]) {
            pOf->mShake[i]--;
            width = 0.16666667f * Vu0IntToFloat(pOf->mShake[i]);
            width_h = 0.5f * width;
            pJnt->mTrans[0] += width * FRAND() - width_h;
            pJnt->mTrans[1] += width * FRAND() - width_h;
            pJnt->mTrans[2] += width * FRAND() - width_h;
        }
        Om_jnt_make_matrix(pJnt);
        if (pOf->mShake[i] > 80) {
            get_hit_work_adr((classHIT *)pOm->mHit, i + 4)->be_flag = 0;
        } else {
            get_hit_work_adr((classHIT *)pOm->mHit, i + 4)->be_flag = 1;
        }
    }
}

#endif
