// Recovered from om44.cpp: om44_wait at 0x3e2c00, 532 bytes.
// om44_wait

#ifndef RECOVERED_OM44_WAIT_CPP
#define RECOVERED_OM44_WAIT_CPP

// Recovered from om44.cpp: om44_wait at 0x3e2c00, 532 bytes. Object 44
// swinging before it falls. Its swing speed is pulled back toward the
// centre and limited, and each time the swing stops at an end it plays the
// creak (when the camera is within 800 units, every other time). Its angle
// moves by the speed within limits and turns the model. Once its story
// flag (113 plus its number) is set it starts to fall from rest, keeping
// joint 2's position as the start of its fall line.

#include "include/vu0.h"

class classPLAYER;
class classWORK_MAN;

struct _JNT_WK {
    sceVu0FMATRIX mMat;            // +0x00
    unsigned char _pad_40[0xe0 - 0x40];
};

class classMODEL {
public:
    unsigned char _pad_0[0x60];
    short mDir_x;                  // +0x60
    unsigned char _pad_62[0x80 - 0x62];
    _JNT_WK * mpJnt;               // +0x80
    unsigned char _pad_84[0x1c0 - 0x84];
};

struct OM44_FREE {
    sceVu0FVECTOR mOld;            // +0x00
    unsigned char _pad_10[4];
    int mRot_spd;                  // +0x14
    int mRot;                      // +0x18
};

class classOM {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0;           // +0x14
    unsigned char mRno1;           // +0x15
    unsigned char mRno2;           // +0x16
    unsigned char mRno3;           // +0x17
    unsigned char mFree0;          // +0x18
    unsigned char _pad_19;
    unsigned char mFree2;          // +0x1a
    unsigned char _pad_1b[0x50 - 0x1b];
    // +0x90 is the model's position.
    classMODEL mModel;             // +0x50
    unsigned char _pad_210[0x240 - 0x210];
    float mSpd_x;                  // +0x240
    float mSpd_y;                  // +0x244
    float mSpd_z;                  // +0x248
    unsigned char _pad_24c[0x780 - 0x24c];
    unsigned char mFree[0x80];     // +0x780
};

extern int DAT_004e69e0;
extern float DAT_004c8b40[4];
extern unsigned int DAT_00552230[];

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" float Fpu_distance(float *, float *);
extern "C" void se_call(unsigned int, void *, float *, unsigned int, signed char, unsigned char);
extern "C" void Om44_SE_Controler(classOM *, unsigned char);

#define ABS(x) ((x) < 0 ? -(x) : (x))
#define OM_POS(p) ((float *)((char *)(p) + 0x90))

// Tests a bit in a flag table.
static inline unsigned int FLAG_CHK(unsigned int * tbl, unsigned int no)
{
    unsigned int * p = &tbl[no >> 5];

    return *p & (1 << (no & 0x1f));
}

void om44_wait(classOM * pOm)
{
    OM44_FREE * pOf = (OM44_FREE *)pOm->mFree;
    classMODEL * pMod = &pOm->mModel;
    int flag;
    classPLAYER * pPl;

    pPl = get_pl_work_adr((classWORK_MAN *)&DAT_004e69e0, 0, 0);
    if (pOf->mRot < 0) {
        pOf->mRot_spd += 0xc000;
    } else if (pOf->mRot > 0) {
        pOf->mRot_spd -= 0xc000;
    }
    if (ABS(pOf->mRot_spd) >= 0x1e0000) {
        if (pOf->mRot_spd < 0) {
            pOf->mRot_spd = -0x1e0000;
        } else {
            pOf->mRot_spd = 0x1e0000;
        }
    }
    if (!pOf->mRot_spd) {
        if (pOm->mFree2) {
            if (Fpu_distance(DAT_004c8b40, OM_POS(pOm)) < 800.0f) {
                se_call(0x1440b00, pOm, OM_POS(pOm), 0, 0, 0);
            }
            pOm->mFree2 = 0;
        } else {
            pOm->mFree2++;
        }
    }
    pOf->mRot += pOf->mRot_spd;
    if (ABS(pOf->mRot) >= 0x3000000) {
        if (pOf->mRot < 0) {
            pOf->mRot = -0x3000000;
        } else {
            pOf->mRot = 0x3000000;
        }
    }
    pMod->mDir_x = pOf->mRot >> 16;
    flag = pOm->mFree0 + 113;
    if (pOm->mFree0 && FLAG_CHK(DAT_00552230, flag)) {
        pOm->mRno0 = 1;
        pOm->mRno1 = 1;
        pOm->mRno2 = 1;
        pOm->mRno3 = 0;
        pOm->mSpd_x = 0.0f;
        pOm->mSpd_y = 0.0f;
        pOm->mSpd_z = 0.0f;
        sceVu0CopyVector(pOf->mOld, pMod->mpJnt[2].mMat[3]);
    }
    Om44_SE_Controler(pOm, 1);
}

#endif
