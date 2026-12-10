// Recovered from c_efc06.cpp: efc0602_fire at 0x21a800, 2540 bytes.
// classEFC06::efc0602_fire, clean C

// classEFC06::efc0602_fire at 0x21a800 (c_efc06.cpp)
// Fire on a model or weapon: follows the attachment point, spawns fire
// children, and every few frames emits sparks whose colour fades with the
// distance to the camera.

#ifndef RECOVERED_EFC0602_FIRE_CPP
#define RECOVERED_EFC0602_FIRE_CPP

#include "include/vu0.h"

union DWORD {
    unsigned long d;
    unsigned int w[2];
    unsigned char b[8];
};

struct BONE {
    unsigned char _pad_0[224];
};

class classOBJ_MODEL {
public:
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x1b - 1];
    unsigned char mMode;            // +0x1b
    unsigned char _pad_1c[0x90 - 0x1c];
    sceVu0FVECTOR mOfs;             // +0x90
    unsigned char _pad_a0[0xd0 - 0xa0];
    BONE *mpBone;                   // +0xd0
    unsigned char _pad_d4[0xe0 - 0xd4];
    sceVu0FMATRIX *mpMtx;           // +0xe0
};

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mKind;            // +0x2
    unsigned char _pad_3[0x397 - 3];
    signed char mType;              // +0x397
};

struct WEP_PARAM {
    unsigned char _pad_0[0xf4];
    float mOfs[3];                  // +0xf4
};

class classEFC06 {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;         // +0x10
    unsigned char _pad_12[0x23 - 0x12];
    unsigned char mAlpha;           // +0x23
    unsigned char _pad_24[0x2c - 0x24];
    unsigned char mRno0;            // +0x2c
    unsigned char _pad_2d[0x40 - 0x2d];
    classOBJ_MODEL *mpObj;          // +0x40
    classWEAPON *mpWep;             // +0x44
    unsigned char _pad_48[0x50 - 0x48];
    sceVu0FVECTOR mPos;             // +0x50
    unsigned char _pad_60[0x90 - 0x60];
    unsigned int mTimer;            // +0x90
    unsigned int mCount;            // +0x94
    unsigned char _pad_98[0xa0 - 0x98];
    unsigned char mMat_no;          // +0xa0

    void efc0602_fire(void);
};

extern WEP_PARAM *DAT_004321f0[];
extern unsigned char DAT_004b1ca8 __attribute__((section(".sdata")));   // Alpha
extern sceVu0FVECTOR DAT_00503b30;                                      // old_pos
extern sceVu0FVECTOR DAT_004c8b40;                                      // camera position
extern unsigned int DAT_004ea16c;
extern unsigned int DAT_004ec270;
extern unsigned int DAT_004ec274;

#define RAND_STEP() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)
#define RAND_STEP2() (DAT_004ec274 = ((DAT_004ec274 << 1) + (DAT_004ec274 >> 31) + 1) ^ 0x873ca9e5u)

unsigned int set_fire_children_efc(float *, classOBJ_MODEL *, classWEAPON *, unsigned char);
float Fpu_distance(float *, float *);
void Set_particle(unsigned long Data0, unsigned long Data1, unsigned long Data2, float Speed, float Range, float *Pos, float *Add);

inline void fire_particle(float *pos, unsigned char num, unsigned int rgba)
{
    DWORD data0;
    DWORD data1;
    float add[4] __attribute__((aligned(16)));

    if (DAT_004ea16c & 0x40000000) {
        data0.w[0] = 2;
        data1.b[0] = num + (RAND_STEP2() & 2);
    } else {
        data0.w[0] = 3072;
        data1.b[0] = num + (RAND_STEP() & 2);
    }
    data0.w[1] = rgba;
    data1.b[1] = 0;
    data1.b[2] = 1;
    data1.b[3] = 3;
    data1.w[1] = 0x0fff07ff;
    add[3] = 0.0f;
    add[2] = 0.0f;
    add[1] = 0.05f;
    add[0] = 0.0f;
    Set_particle(data0.d, data1.d, 0, 0.4f, 0.0f, pos, add);
}

void classEFC06::efc0602_fire(void)
{
    sceVu0FVECTOR efc_pos;
    float dist;
    float rate;
    unsigned int rgba;
    unsigned char num;
    unsigned int flag = 0;

    switch (mRno0) {
    case 0:
        mTimer = 0;
        mCount = 4;
        mRno0++;
        DAT_004b1ca8 = mAlpha;
        sceVu0CopyVector(DAT_00503b30, efc_pos);
        break;
    case 1:
        if (mpObj->mMode == 1 || (mpObj->mFlag & 0x18)) {
            mStatus |= 0x8000;
            mAlpha = 0;
            sceVu0CopyVector(DAT_00503b30, efc_pos);
            return;
        }
        mAlpha = DAT_004b1ca8;
        if (mpObj->mMode == 2) {
            mStatus &= ~1;
        } else {
            mStatus |= 1;
        }
        if (mpWep && mpWep->mType == 6 && mpWep->mKind != 5 && mpWep->mKind != 216) {
            flag = 1;
        }
        if (flag) {
            sceVu0CopyVector(efc_pos, (float *)&DAT_004321f0[mpWep->mKind]);
            efc_pos[0] = DAT_004321f0[mpWep->mKind]->mOfs[0];
            efc_pos[1] = DAT_004321f0[mpWep->mKind]->mOfs[1];
            efc_pos[2] = 50.0f - DAT_004321f0[mpWep->mKind]->mOfs[2];
            efc_pos[3] = 1.0f;
            sceVu0ApplyMatrix(efc_pos, (float (*)[4])&mpObj->mpBone[mMat_no], efc_pos);
            sceVu0AddVector(efc_pos, mpObj->mOfs, efc_pos);
            efc_pos[3] = 1.0f;
            sceVu0CopyVector(mPos, efc_pos);
            if (mpObj->mMode != 2) {
                set_fire_children_efc(mPos, mpObj, mpWep, 7);
            }
            num = 2;
            sceVu0CopyVector(DAT_00503b30, DAT_004c8b40);
            dist = 3000.0f - Fpu_distance(DAT_00503b30, efc_pos);
            if (dist < 0.0f) {
                rgba = 0x3f18407f;
            } else {
                rate = dist / 3000.0f;
                rgba = (unsigned char)(255.0f * rate) + ((unsigned char)(128.0f * rate) << 8) +
                       ((unsigned char)(48.0f * rate) << 16) + ((unsigned char)(127.0f * rate) << 24);
            }
            if (mpObj->mMode != 2) {
                fire_particle(efc_pos, num, rgba);
            }
        } else {
            efc_pos[0] = 0.0f;
            efc_pos[1] = 0.0f;
            efc_pos[2] = 50.0f;
            efc_pos[3] = 1.0f;
            sceVu0ApplyMatrix(efc_pos, mpObj->mpMtx[mMat_no], efc_pos);
            sceVu0CopyVector(mPos, efc_pos);
            if (mTimer == 0) {
                if (mpObj->mMode != 2) {
                    set_fire_children_efc(mPos, mpObj, mpWep, 7);
                }
                mTimer = RAND_STEP() & 4;
            } else {
                mTimer--;
            }
            mCount++;
            if (mCount & 4) {
                dist = Fpu_distance(DAT_00503b30, efc_pos) - 6.0f;
                if (dist > 0.0f) {
                    num = (unsigned char)(dist / 6.0f / 2.0f);
                    if (num > 6) {
                        num = 6;
                    }
                    num += 2;
                } else {
                    num = 2;
                }
                sceVu0CopyVector(DAT_00503b30, DAT_004c8b40);
                dist = 3000.0f - Fpu_distance(DAT_00503b30, efc_pos);
                if (dist < 0.0f) {
                    rgba = 0x3f18407f;
                } else {
                    rate = dist / 3000.0f;
                    rgba = (unsigned char)(255.0f * rate) + ((unsigned char)(128.0f * rate) << 8) +
                           ((unsigned char)(48.0f * rate) << 16) + ((unsigned char)(127.0f * rate) << 24);
                }
                if (mpObj->mMode != 2) {
                    fire_particle(efc_pos, num, rgba);
                }
                mCount = 0;
            }
        }
        sceVu0CopyVector(DAT_00503b30, efc_pos);
        break;
    }
}

#endif
