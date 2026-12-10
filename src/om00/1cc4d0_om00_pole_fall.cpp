// Recovered from om00.cpp: om00_pole_fall at 0x1cc4d0, 864 bytes.

// Recovered from om00.cpp: om00_pole_fall at 0x1cc4d0, 864 bytes.
// Falling pole (object 00). Each frame the base joint turns toward the
// fall direction. The fall runs in steps: start sound; tip over with an
// accelerating speed until 90 degrees, then either settle (when facing
// the fall direction) or skip the bounce; on impact add the screen hit,
// set the progress flag, shake the screen and throw up sand; bounce the
// two upper joints back; finally fall flat to 180 degrees, hide every
// part and return 1 once.

#ifndef RECOVERED_OM00_POLE_FALL_CPP
#define RECOVERED_OM00_POLE_FALL_CPP

#include "include/vu0.h"

class classMODEL_BASE {
public:
    void parts_disp_off(int);
};

class classSCREEN_EFFECT {
public:
    void quake_on(unsigned char, unsigned short, unsigned short, unsigned short);
};

struct _JNT_WK {
    unsigned char _pad_0[0xc0];
    short mAng[2];                  // +0xc0
    unsigned char _pad_c4[0x1c];
};

struct OM00_FREE {
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[7];
    short mCnt;                     // +0x8
    short mFall_dir;                // +0xa
    float *mpPos[3];                // +0xc
};

class classOM {
public:
    unsigned char _pad_0[0x18];
    unsigned char mStep;            // +0x18
    unsigned char mSpd;             // +0x19
    unsigned char _pad_1a[0x36];
    classMODEL_BASE mModel;         // +0x50
    unsigned char _pad_51[0x3f];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mAng_y;                   // +0xb2
    unsigned char _pad_b4[4];
    unsigned short mParts_num;      // +0xb8
    unsigned char _pad_ba[0x16];
    _JNT_WK *mpJnt;                 // +0xd0
    unsigned char _pad_d4[0xc];
    float (*mpMat)[4];              // +0xe0
    unsigned char _pad_e4[0x1a8];
    unsigned int mCondition;        // +0x28c
    unsigned char _pad_290[0x4f0];
    unsigned char mOm_free[32];     // +0x780
};

extern classSCREEN_EFFECT DAT_004e6980;
extern unsigned int DAT_00552244;

extern "C" int Dir_move_diff(short *, short, short, int);
extern "C" void se_call(unsigned int, classOM *, float *, unsigned int, signed char, unsigned char);
extern "C" int om00_add_scr_hit(classOM *, unsigned char);
void *Set_all_tbl_efc_pos(unsigned short, unsigned int, float *);

extern "C" int om00_pole_fall(classOM * pOm)
{
    _JNT_WK * pJnt;
    OM00_FREE * pOf = (OM00_FREE *)pOm->mOm_free;
    int ret = 0;
    sceVu0FVECTOR sand_pos;
    int i;

    pJnt = pOm->mpJnt;
    Dir_move_diff(&pJnt[0].mAng[1], pOf->mFall_dir - pOm->mAng_y, 24, 20);
    switch (pOm->mStep) {
    case 0:
        se_call(0x1000b00, pOm, pOm->mPos, 0, 0, 0);
        pOm->mStep++;
    case 1:
        pOm->mSpd += 2;
        if (pOm->mSpd > 128) {
            pOm->mSpd = 128;
        }
        pJnt[0].mAng[0] += (short)(pOm->mSpd >> 4);
        pJnt[1].mAng[0] -= (short)(pOm->mSpd >> 5);
        pJnt[2].mAng[0] -= (short)(pOm->mSpd >> 5);
        if (pJnt[0].mAng[0] > 1024) {
            if (((pOf->mFall_dir - pOm->mAng_y + 256) & 0xfff) < 512) {
                pOm->mStep++;
                pOm->mSpd = 0;
                pJnt[0].mAng[0] = 1024;
            } else {
                pOm->mStep = 4;
            }
        }
        break;
    case 2:
        pOm->mStep++;
        om00_add_scr_hit(pOm, 2);
        DAT_00552244 |= 8;
        pOm->mCondition |= 1;
        se_call(0x2000b00, pOm, pOm->mPos, 0, 0, 0);
        DAT_004e6980.quake_on(0, 0, 768, 60);
        Vu0CopyVector(sand_pos, pOm->mpMat[7]);
        Set_all_tbl_efc_pos(46, 0x800, sand_pos);
    case 3:
        pOm->mSpd += 2;
        if (pOm->mSpd > 64) {
            pOm->mSpd = 64;
        }
        pJnt[1].mAng[0] -= (short)(pOm->mSpd >> 3);
        pJnt[2].mAng[0] += (short)(pOm->mSpd >> 3);
        if (pJnt[1].mAng[0] < -896) {
            pJnt[1].mAng[0] = -896;
        }
        if (pJnt[2].mAng[0] > 0) {
            pJnt[2].mAng[0] = 0;
        }
        if (pJnt[1].mAng[0] == 0 && pJnt[2].mAng[0] == 0) {
            pOm->mStep = 5;
        }
        break;
    case 4:
        pJnt[0].mAng[0] += (short)(pOm->mSpd >> 4);
        if (pJnt[0].mAng[0] > 2048) {
            ret = 1;
            pOm->mStep++;
            pJnt[0].mAng[0] = 2048;
            for (i = 0; i < pOm->mParts_num; i++) {
                pOm->mModel.parts_disp_off(i);
            }
            se_call(0x2000b00, pOm, pOm->mPos, 0, 0, 0);
        }
        break;
    case 5:
        break;
    }
    return ret;
}

#endif
