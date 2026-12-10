// Recovered from c_efc05.cpp: efc0505_blood_finish at 0x1979b0, 876 bytes.

// Recovered from c_efc05.cpp: classEFC05::efc0505_blood_finish at 0x1979b0, 876 bytes.
// Blood from a finishing blow (twin of efc0508_blood_thrust; the trail is
// not scaled toward the joint here: the ratio is computed, then overwritten with 1). It allocates a vertex trail, then fades and
// grows each frame, switching to thinner trail textures as its alpha drops
// below a half, a third and a quarter of the start value. When the alpha
// runs out it spawns a blood pool on the ground and ends. While m78 and m90
// have opposite signs, m78 is pushed by 2 * m88; m80 and m84 decay by 0.9.
// While it is still on its first texture the trail is pulled toward the
// wound joint, and after that the trail moves on its own.

#ifndef RECOVERED_EFC0505_BLOOD_FINISH_CPP
#define RECOVERED_EFC0505_BLOOD_FINISH_CPP

#include "include/vu0.h"

struct EFC_VTX_HEAD {
    unsigned char mNum;             // +0x0
    unsigned char mAlpha;           // +0x1
    unsigned char _pad_2[2];
    sceVu0FVECTOR *pVtx;            // +0x4
};

class classEFFECT {
public:
    unsigned int vertex_malloc(unsigned int Data);
    void vertex_move(unsigned int Flag);
};

class classEFC05 : public classEFFECT {
public:
    unsigned char _pad_0[4];
    unsigned int m4;                // +0x4
    unsigned char _pad_8[8];
    unsigned short mStatus;         // +0x10
    unsigned char _pad_12[6];
    int *mpAnim;                    // +0x18
    unsigned char *mpAnim_data;     // +0x1c
    unsigned char mCol[4];          // +0x20
    unsigned short mSize;           // +0x24
    unsigned char _pad_26[4];
    unsigned char mAnim_cnt;        // +0x2a
    unsigned char _pad_2b;
    unsigned char mRno0;            // +0x2c
    unsigned char _pad_2d[0xb];
    EFC_VTX_HEAD *mpData;           // +0x38
    unsigned char _pad_3c[0x14];
    sceVu0FVECTOR mPos;             // +0x50
    unsigned char _pad_60[0x18];
    float m78;                      // +0x78
    unsigned char _pad_7c[4];
    float m80;                      // +0x80
    float m84;                      // +0x84
    float m88;                      // +0x88
    unsigned char _pad_8c[4];
    float m90;                      // +0x90
    unsigned int mAlpha;            // +0x94
    float (*mpMat)[4];              // +0x98
    int mStep;                      // +0x9c

    inline void efc0505_blood_finish(void);
};

extern unsigned char DAT_004e7490[];
extern "C" classEFC05 * call(void *, unsigned long);
extern "C" void efc0502_blood_earth_init(classEFC05 *, classEFC05 *);

inline void classEFC05::efc0505_blood_finish(void)
{
    classEFC05 * pEfc_child;
    float (*pMat)[4];
    EFC_VTX_HEAD * pVh;
    int div_num;
    int cnt;
    sceVu0FVECTOR temp_vec;
    sceVu0FVECTOR temp_vec2;
    float f_cnt;
    float f_num;
    float ratio;

    pMat = mpMat;
    switch (mRno0) {
    case 0:
        if (vertex_malloc(0x17f1803) == 0) {
            mStatus |= 0x8000;
            return;
        }
        mRno0 = 1;
        mStep = 0;
        break;
    case 1:
        mSize += 72;
        if (--mCol[3] == 0) {
            mRno0 = 2;
        }
        if (mStep == 2 && mCol[3] < (mAlpha >> 2)) {
            mpAnim_data = (unsigned char *)(mpAnim + mpAnim[5]);
            mAnim_cnt = mpAnim_data[2];
            mStep = 3;
        } else if (mStep == 1 && mCol[3] < mAlpha / 3) {
            mpAnim_data = (unsigned char *)(mpAnim + mpAnim[4]);
            mAnim_cnt = mpAnim_data[2];
            mStep = 2;
        } else if (mStep == 0 && mCol[3] < (mAlpha >> 1)) {
            mpAnim_data = (unsigned char *)(mpAnim + mpAnim[3]);
            mAnim_cnt = mpAnim_data[2];
            mStep = 1;
        }
        mpData->mAlpha = mCol[3];
        break;
    case 2:
        if ((pEfc_child = call(DAT_004e7490, ((unsigned long)m4 & 0xffffffffUL) << 32)) != 0) {
            efc0502_blood_earth_init(pEfc_child, this);
        }
        mStatus |= 0x8000;
        break;
    }
    if (m90 * m78 < 0.0f) {
        m78 -= 2.0f * m88;
    }
    m80 *= 0.9f;
    m84 *= 0.9f;
    if (mStep == 0) {
        pVh = mpData;
        if (pVh != 0) {
            div_num = pVh->mNum;
            f_num = (float)div_num;
            sceVu0SubVector(temp_vec, pMat[3], pVh->pVtx[div_num]);
            for (; div_num > 0; div_num--) {
                cnt = div_num - 1;
                f_cnt = (float)div_num;
                sceVu0CopyVector(pVh->pVtx[div_num], pVh->pVtx[cnt]);
                ratio = f_cnt / (2.0f * f_num);
                ratio = 1.0f;
                sceVu0ScaleVector(temp_vec2, temp_vec, ratio);
                sceVu0AddVector(pVh->pVtx[div_num], pVh->pVtx[div_num], temp_vec2);
            }
            sceVu0CopyVector(pVh->pVtx[0], mPos);
        }
    } else {
        vertex_move(1);
    }
}

extern "C" void efc0505_blood_finish(classEFC05 *pEfc)
{
    pEfc->efc0505_blood_finish();
}

#endif
