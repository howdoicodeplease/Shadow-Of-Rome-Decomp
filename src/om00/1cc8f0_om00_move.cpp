// Recovered from om00.cpp: om00_move at 0x1cc8f0, 4244 bytes.
// Fable clean C

#ifndef RECOVERED_OM00_MOVE_CPP
#define RECOVERED_OM00_MOVE_CPP

// om00_move at 0x1cc8f0, 4244 bytes. Pole object (object 00): sways its two
// upper joints every frame; takes hits, shakes when hit and falls once the
// accumulated damage passes 80.

#include "include/vu0.h"

class classHIT;
class classLOCKON;
class classLOCKON_MAN;

struct HIT_WORK {
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
};

struct _JNT_WK {
    unsigned char _pad_0[0x38];
    float mScale;                   // +0x38
    unsigned char _pad_3c[0x84];
    short mAng[2];                  // +0xc0
    unsigned char _pad_c4[0x1c];
};

struct OM00_FREE {
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1;
    short mYure[3];                 // +0x2
    short mCnt;                     // +0x8
    short mFall_dir;                // +0xa
};

struct ATTACKER {
    unsigned char _pad_0;
    unsigned char mKind;            // +0x1
    unsigned char _pad_2[0x395];
    signed char m397;               // +0x397
};

class classOM {
public:
    unsigned char _pad_0[4];
    unsigned char mDisp;            // +0x4
    unsigned char _pad_5[0xf];
    unsigned char mRno[4];          // +0x14
    unsigned char mStep;            // +0x18
    unsigned char mSpd;             // +0x19
    unsigned char _pad_1a[0x76];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mAng_y;                   // +0xb2
    unsigned char _pad_b4[0x1c];
    _JNT_WK *mpJnt;                 // +0xd0
    unsigned char _pad_d4[0x19c];
    short mTimer;                   // +0x270
    unsigned char _pad_272[0x1a];
    unsigned int mCondition;        // +0x28c
    unsigned char _pad_290[0x1a0];
    unsigned char mHit[0xc];        // +0x430
    unsigned char mLockon[0x2c];    // +0x43c
    unsigned short mHit_dir;        // +0x468
    unsigned char _pad_46a[0xe];
    ATTACKER *mpAttacker;           // +0x478
    unsigned char _pad_47c[0x51];
    unsigned char m4cd;             // +0x4cd
    unsigned char _pad_4ce[0x2b2];
    unsigned char mOm_free[32];     // +0x780
};

extern unsigned int DAT_004ec270;
extern unsigned char DAT_004e7080[];
extern unsigned char DAT_004b1ba4[] __attribute__((section(".sdata")));

extern "C" float sinf(float);
extern "C" float cosf(float);
extern "C" void Om_jnt_make_matrix__FP7_JNT_WK(_JNT_WK *);
extern "C" int damage_check(classOM *, unsigned int, unsigned int);
extern "C" HIT_WORK *get_hit_work_adr__8classHITFi(void *, int);
extern "C" void *Set_all_tbl_efc_pos__FUsUiPf(unsigned short, unsigned int, float *);
extern "C" void se_call(unsigned int, classOM *, float *, unsigned int, signed char, unsigned char);
extern "C" signed char set_common_vib(void *, unsigned char, unsigned char, signed char);
extern "C" int lockon_entry__15classLOCKON_MANFP11classLOCKONUc(void *, void *, unsigned char);
extern "C" int om00_pole_fall(classOM *);
extern "C" void free__11classLOCKONFv(void *);

#define Rand() (DAT_004ec270 =     ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

#define PI 3.1415927f

static inline void om00_yure(classOM *pOm, float amp)
{
    _JNT_WK *pJnt;
    OM00_FREE *pOf;

    pJnt = pOm->mpJnt;
    pOf = (OM00_FREE *)pOm->mOm_free;
    pOf->mYure[0] += (short)((Rand() & 0xf) + 96);
    pOf->mYure[1] += (short)((Rand() & 0xf) + 128);
    pOf->mYure[2] += (short)((Rand() & 0xf) + 32);
    pJnt[2].mAng[1] = (short)(60.0f * sinf(PI * (float)((pOf->mYure[0] >> 2) & 0xfff) / 2048.0f));
    pJnt[3].mAng[1] = (short)(100.0f * sinf(PI * (float)((pOf->mYure[1] >> 2) & 0xfff) / 2048.0f));
    pJnt[2].mScale = 0.25f * amp * (1.0f + cosf(PI * (float)((pOf->mYure[2] >> 1) & 0xfff) / 2048.0f));
    pJnt[3].mScale = 0.5f * amp * (1.0f + sinf(PI * (float)((pOf->mYure[2] >> 1) & 0xfff) / 2048.0f));
    Om_jnt_make_matrix__FP7_JNT_WK(&pJnt[0]);
    Om_jnt_make_matrix__FP7_JNT_WK(&pJnt[1]);
    Om_jnt_make_matrix__FP7_JNT_WK(&pJnt[2]);
    Om_jnt_make_matrix__FP7_JNT_WK(&pJnt[3]);
}

static inline unsigned char om00_furue(classOM *pOm)
{
    _JNT_WK *pJnt;
    unsigned char ret;

    pJnt = pOm->mpJnt;
    ret = 0;
    if (pOm->mTimer) {
        pOm->mTimer--;
        pJnt[0].mAng[0] = (short)(0.1f * ((float)pOm->mTimer * sinf((float)(pOm->mTimer * 200))));
        pJnt[1].mAng[0] = (short)(0.1f * ((float)pOm->mTimer * sinf((float)(pOm->mTimer * 200))));
    } else {
        ret = 0;
    }
    return ret;
}

void om00_move(classOM *pOm)
{
    _JNT_WK *pJnt;
    OM00_FREE *pOf;
    unsigned char vib_size;
    int damage;
    sceVu0FVECTOR pos;
    float ratio;

    pJnt = pOm->mpJnt;
    pOf = (OM00_FREE *)pOm->mOm_free;
    if (pOm->mDisp) {
        om00_yure(pOm, 80.0f);
        return;
    }
    switch (pOm->mRno[2]) {
    case 0:
        damage = damage_check(pOm, 0, 3);
        if (damage) {
            sceVu0CopyVector(pos, get_hit_work_adr__8classHITFi(pOm->mHit, 0)->mPos);
            ratio = 1.0f / pos[3];
            pos[0] *= ratio;
            pos[1] *= ratio;
            pos[2] *= ratio;
            pos[3] = 1.0f;
            Set_all_tbl_efc_pos__FUsUiPf(46, 0x800, pos);
            pOf->mCnt += (short)damage;
            if (pOf->mCnt > 80) {
                if (pOm->mpAttacker && pOm->mpAttacker->mKind == 4 && pOm->mpAttacker->m397 != 2) {
                    pOf->mFall_dir = pOm->mAng_y;
                } else {
                    pOf->mFall_dir = pOm->mHit_dir;
                    if (((pOf->mFall_dir - pOm->mAng_y + 256) & 0xfff) < 512) {
                        pOf->mFall_dir = pOm->mAng_y;
                    }
                }
                pOm->mRno[0] = 1;
                pOm->mRno[1] = 1;
                pOm->mRno[2] = 1;
                pOm->mRno[3] = 0;
                vib_size = 7;
                se_call(0xb00, pOm, pOm->mPos, 0, 0, 0);
            } else {
                pOm->m4cd = 30;
                pOm->mTimer = 90;
                pOm->mRno[0] = 1;
                pOm->mRno[1] = 1;
                pOm->mRno[2] = 0;
                pOm->mRno[3] = 1;
                vib_size = 2;
                se_call(0xb00, pOm, pOm->mPos, 0, 0, 0);
            }
            set_common_vib(DAT_004b1ba4, 0, 5, vib_size);
        }
        switch (pOm->mRno[3]) {
        case 0:
            om00_yure(pOm, 80.0f);
            lockon_entry__15classLOCKON_MANFP11classLOCKONUc(DAT_004e7080, pOm->mLockon, 0);
            break;
        case 1:
            om00_yure(pOm, 80.0f);
            if (om00_furue(pOm)) {
                pOm->mRno[0] = 1;
                pOm->mRno[1] = 1;
                pOm->mRno[2] = 0;
                pOm->mRno[3] = 0;
            }
            lockon_entry__15classLOCKON_MANFP11classLOCKONUc(DAT_004e7080, pOm->mLockon, 0);
            break;
        }
        break;
    case 1:
        pOm->m4cd = 1;
        switch (pOm->mRno[3]) {
        case 0:
            pOm->mRno[3]++;
            pOm->mStep = 0;
            pOm->mSpd = 0;
            break;
        case 1:
            om00_yure(pOm, 80.0f);
            if (om00_pole_fall(pOm)) {
                pOm->mRno[3]++;
                pOm->mTimer = 90;
                pOm->mCondition |= 1;
                free__11classLOCKONFv(pOm->mLockon);
            }
            break;
        case 2:
            om00_yure(pOm, 80.0f * ((float)pOm->mTimer / 90.0f));
            if (pOm->mTimer-- < 0) {
                pOm->mRno[3]++;
                pOm->mTimer = 0;
            }
            break;
        case 3:
            break;
        }
        break;
    }
}

#endif
