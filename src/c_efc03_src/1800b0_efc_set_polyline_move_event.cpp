// Recovered from c_efc03_src.cpp: efc_set_polyline_move_event at 0x1800b0, 1504 bytes.
// efc_set_polyline_move family

#ifndef RECOVERED_EFC_SET_POLYLINE_MOVE_EVENT_CPP
#define RECOVERED_EFC_SET_POLYLINE_MOVE_EVENT_CPP

// Recovered from efc_set_polyline.cpp: classEFC_SET_STAND::
// efc_set_polyline_move_event at 0x1800b0, 1504 bytes. Per-frame update of a
// polyline effect. It decides whether the effect is shown, steps the colour
// animation, the alpha fade and the radius fade (each a sine wave or a
// random flicker). The first frame lays the line's vertices out evenly
// between the start position and the start plus the end offset. Then the
// head vertex takes the alpha (unless the set data says otherwise) and the
// vertices are moved.

#include "include/vu0.h"

class classEFFECT;

struct EFC_VTX_HEAD {
    unsigned char mNum;            // +0x0
    unsigned char mA;              // +0x1
    unsigned char _pad_2[2];
    sceVu0FVECTOR * pVtx;          // +0x4
};

struct EFC_SET_DATA_POLYLINE {
    unsigned char _pad_0[0xb];
    unsigned char alpha;           // +0x0b
    unsigned char _pad_c;
    unsigned char disp_mode;       // +0x0d
    unsigned char _pad_e;
    unsigned char disp_mask;       // +0x0f
    unsigned char _pad_10[0x24 - 0x10];
    unsigned short radius;         // +0x24
    unsigned char _pad_26[0x2d - 0x26];
    unsigned char flag_2d;         // +0x2d
    unsigned char _pad_2e[0x32 - 0x2e];
    unsigned short fade_spd;       // +0x32
    unsigned char _pad_34[2];
    unsigned short size_spd;       // +0x36
};

class classEFC_SET_STAND {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;        // +0x10
    unsigned char _pad_12[0x20 - 0x12];
    unsigned int mRgba;            // +0x20
    unsigned short mRadius;        // +0x24
    unsigned char _pad_26[0x2d - 0x26];
    unsigned char mRno1;           // +0x2d
    unsigned char _pad_2e[0x38 - 0x2e];
    EFC_VTX_HEAD * mpVertex;       // +0x38
    unsigned char _pad_3c[0x50 - 0x3c];
    sceVu0FVECTOR mPos;            // +0x50
    unsigned char _pad_60[0x80 - 0x60];
    sceVu0FVECTOR mOfs;            // +0x80
    EFC_SET_DATA_POLYLINE * mpData; // +0x90
    unsigned char _pad_94[0x98 - 0x94];
    unsigned char mCol_flag;       // +0x98
    unsigned char mCol_add;        // +0x99
    signed char mCol_wait;         // +0x9a
    unsigned char mCol_no;         // +0x9b
    unsigned int * mpCol_tbl;      // +0x9c
    unsigned char mFade_flag;      // +0xa0
    unsigned char mFade_type;      // +0xa1
    unsigned short mFade_angle;    // +0xa2
    float mFade_width;             // +0xa4
    unsigned char mSize_flag;      // +0xa8
    unsigned char mSize_type;      // +0xa9
    unsigned short mSize_angle;    // +0xaa
    float mSize_width;             // +0xac
    void efc_set_polyline_move_event(void);
};

// Sine table, 4096 entries for one turn.
extern float DAT_004232f0[4096];
extern unsigned int DAT_004ea16c;
extern unsigned char DAT_004e74a5;

extern "C" void vertex_move(classEFFECT *, unsigned int);

// Pseudo-random seed of the event effects, stepped in place as one assignment expression.
extern unsigned int DAT_004ec274;
#define RAND_STEP() (DAT_004ec274 = \
    ((DAT_004ec274 << 1) + (DAT_004ec274 >> 31) + 1) ^ 0x873ca9e5u)

// Scratchpad work vectors.
#define SPR_V(n) ((float *)(0x70000000 + (n) * 16))

inline int disp_check(unsigned char mode, unsigned char mask)
{
    if (mode) {
        if (DAT_004ea16c & 0x40000000) {
            if (mode & 2) {
                return 0;
            }
        } else {
            if (mode & 1) {
                return 0;
            }
        }
    }
    if (mask) {
        if (!(unsigned char)~(mask | DAT_004e74a5)) {
            return 0;
        }
    }
    return 1;
}

void classEFC_SET_STAND::efc_set_polyline_move_event(void)
{
    EFC_VTX_HEAD * pVh;
    int ctr;
    float rate;

    if (disp_check(mpData->disp_mode, mpData->disp_mask)) {
        mStatus |= 1;
    } else {
        mStatus &= 0xfffe;
    }
    if ((mCol_flag & 0x40) ? 1 : 0) {
        if (--mCol_wait <= 0) {
            unsigned int no = mCol_no + mCol_add;
            int temp = 0xff >> ((mCol_flag & 0x30) >> 4);
            if (no > temp) {
                if (mCol_flag & 0x80) {
                    no = no - temp - 1;
                } else {
                    no = temp;
                    mCol_flag &= 0xbf;
                }
            }
            mCol_no = no;
            mCol_wait = mCol_flag & 0xf;
        }
        mRgba = (mRgba & 0xff000000) | (mpCol_tbl[mCol_no] & 0xffffff);
    }
    if (mFade_flag) {
        if (mFade_type == 0) {
            float * pSin = DAT_004232f0;
            float s = pSin[(short)mFade_angle & 0xfff];
            int base = mpData->alpha;
            ((unsigned char *)this)[0x23] = base + (unsigned char)(mFade_width * (0.5f * (1.0f + s)));
            mFade_angle = (mFade_angle + mpData->fade_spd) & 0xfff;
        } else {
            int a = ((unsigned char *)this)[0x23];
            int n;
            if (RAND_STEP() & 1) {
                n = a + ((unsigned char *)this)[0xa4];
                if (((unsigned char *)this)[0xa3] < n) {
                    n = ((unsigned char *)this)[0xa3];
                }
            } else {
                n = a - ((unsigned char *)this)[0xa4];
                if (n < ((unsigned char *)this)[0xa2]) {
                    n = ((unsigned char *)this)[0xa2];
                }
            }
            ((unsigned char *)this)[0x23] = n;
        }
    }
    if (mSize_flag) {
        if (mSize_type == 0) {
            float * pSin = DAT_004232f0;
            float s = pSin[(short)mSize_angle & 0xfff];
            int base = mpData->radius;
            mRadius = base + (unsigned short)(mSize_width * (0.5f * (1.0f + s)));
            mSize_angle = (mSize_angle + mpData->size_spd) & 0xfff;
        } else {
            int a = mRadius;
            int n;
            if ((RAND_STEP() >> 3) & 1) {
                n = a + ((unsigned short *)this)[0xae / 2];
                if (((unsigned short *)this)[0xac / 2] < n) {
                    n = ((unsigned short *)this)[0xac / 2];
                }
            } else {
                n = a - ((unsigned short *)this)[0xae / 2];
                if (n < ((unsigned short *)this)[0xaa / 2]) {
                    n = ((unsigned short *)this)[0xaa / 2];
                }
            }
            mRadius = n;
        }
    }
    if (mRno1 == 0) {
        pVh = mpVertex;
        sceVu0CopyVector(SPR_V(0), mPos);
        Vu0AddVector(SPR_V(1), mPos, mOfs);
        sceVu0CopyVector(pVh->pVtx[0], SPR_V(0));
        sceVu0CopyVector(pVh->pVtx[pVh->mNum], SPR_V(1));
        for (ctr = 1; ctr < pVh->mNum; ctr++) {
            rate = (float)ctr / (float)(unsigned int)pVh->mNum;
            sceVu0ScaleVector(SPR_V(2), SPR_V(0), 1.0f - rate);
            sceVu0ScaleVector(SPR_V(3), SPR_V(1), rate);
            Vu0AddVector(pVh->pVtx[ctr], SPR_V(2), SPR_V(3));
            pVh->pVtx[ctr][3] = 1.0f;
        }
        mRno1 = 1;
    }
    if (!((mpData->flag_2d & 8) >> 3)) {
        mpVertex->mA = ((unsigned char *)this)[0x23];
    }
    vertex_move((classEFFECT *)this, 0);
}

#endif
