// Recovered from c_efc03_src.cpp: efc_set_polyline_init_event at 0x180690, 1292 bytes.
// polyline init; named seed

#ifndef RECOVERED_EFC_SET_POLYLINE_INIT_EVENT_CPP
#define RECOVERED_EFC_SET_POLYLINE_INIT_EVENT_CPP

// Recovered from efc_set_polyline.cpp: classEFC_SET_STAND::
// efc_set_polyline_init_event at 0x180690, 1292 bytes. The polyline version of
// efc_set_stand_init: the polyline parameter picks the entry type and the
// vertex count, the vertices are allocated (the effect dies when that
// fails), and the line runs from the set position to the point at +0x60.

#include "include/vu0.h"

class classEFFECT;
struct EFC_PCKT_POLYGON;

struct EFC_SET_DATA_STAND {
    unsigned char _pad_0[4];
    unsigned short status;         // +0x04
    unsigned char alpha_type;      // +0x06
    unsigned char clut_no;         // +0x07
    unsigned char _pad_8[3];
    unsigned char alpha;           // +0x0b
    unsigned char _pad_c[2];
    unsigned char flag_0e;         // +0x0e
    unsigned char _pad_f;
    sceVu0FVECTOR pos;             // +0x10
    unsigned char seq0;            // +0x20
    unsigned char seq1;            // +0x21
    unsigned char seq2;            // +0x22
    unsigned char seq3;            // +0x23
    unsigned short radius;         // +0x24
    unsigned short angle;          // +0x26
    unsigned char radius_bits;     // +0x28
    unsigned char angle_bits;      // +0x29
    short z_ofs;                   // +0x2a
    unsigned char entry_type;      // +0x2c
    unsigned char polyline_param;  // +0x2d
    unsigned char _pad_2e[2];
    unsigned short fade_range;     // +0x30
    unsigned short fade_type;      // +0x32
    unsigned short size_range;     // +0x34
    unsigned short size_type;      // +0x36
    unsigned char _pad_38[0x60 - 0x38];
    sceVu0FVECTOR end_pos;         // +0x60
};

class classEFC_SET_STAND {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;        // +0x10
    unsigned char mAlpha_type;     // +0x12
    unsigned char mClut_no;        // +0x13
    unsigned char _pad_14[0x23 - 0x14];
    unsigned char mA;              // +0x23
    unsigned short mRadius;        // +0x24
    unsigned short mAngle;         // +0x26
    short mZ_ofs;                  // +0x28
    unsigned char _pad_2a[0x4e - 0x2a];
    unsigned char mEntry_type;     // +0x4e
    unsigned char _pad_4f;
    sceVu0FVECTOR mPos;            // +0x50
    sceVu0FVECTOR mPos_old;        // +0x60
    unsigned char _pad_70[0x80 - 0x70];
    sceVu0FVECTOR mLine;           // +0x80
    EFC_SET_DATA_STAND * mpData;   // +0x90
    unsigned char _pad_94[0xa0 - 0x94];
    unsigned char mFade_flag;      // +0xa0
    unsigned char mFade_type;      // +0xa1
    unsigned char mFade_a2;        // +0xa2
    unsigned char mFade_a3;        // +0xa3
    unsigned char mFade_a4;        // +0xa4
    unsigned char _pad_a5[3];
    unsigned char mSize_flag;      // +0xa8
    unsigned char mSize_type;      // +0xa9
    unsigned short mSize_aa;       // +0xaa
    unsigned short mSize_ac;       // +0xac
    unsigned short mSize_ae;       // +0xae
    void efc_set_polyline_init_event(EFC_SET_DATA_STAND * pData);
};

extern "C" void set_color_animation(classEFC_SET_STAND *, unsigned int);
extern "C" unsigned int vertex_malloc(classEFFECT *, unsigned int);
extern "C" void seq_pat_no_calc(classEFFECT *, unsigned char, unsigned char, unsigned char, unsigned char, unsigned int, unsigned int, EFC_PCKT_POLYGON *);

// Pseudo-random seed of the event effects, stepped in place as one assignment expression.
extern unsigned int DAT_004ec274;
#define RAND_STEP() (DAT_004ec274 = \
    ((DAT_004ec274 << 1) + (DAT_004ec274 >> 31) + 1) ^ 0x873ca9e5u)

void classEFC_SET_STAND::efc_set_polyline_init_event(EFC_SET_DATA_STAND * pData)
{
    unsigned char polyline_param;
    unsigned int r;
    int range;
    int end;
    unsigned int r_size;
    int size_end;
    int size;

    mpData = pData;
    mStatus = pData->status | 1;
    if (mStatus & 2) {
        mStatus |= 6;
    }
    mAlpha_type = pData->alpha_type;
    mClut_no = pData->clut_no;
    set_color_animation(this, RAND_STEP());
    mZ_ofs = pData->z_ofs;
    if (pData->flag_0e) {
        mStatus |= 0x400;
    }
    polyline_param = pData->polyline_param;
    switch (polyline_param & 3) {
    case 0:
        mEntry_type = ((polyline_param & 4) >> 2) ? 18 : 3;
        break;
    case 1:
        mEntry_type = ((polyline_param & 4) >> 2) ? 19 : 16;
        break;
    default:
        mEntry_type = ((polyline_param & 4) >> 2) ? 20 : 5;
        break;
    }
    if (!vertex_malloc((classEFFECT *)this,
                       mEntry_type |
                       ((unsigned char)(((polyline_param & 0x70) >> 4) * 2 + 4) << 8) |
                       ((unsigned char)(((polyline_param & 8) >> 3) ? 0 : mA) << 16) |
                       0x1000000)) {
        mStatus |= 0x8000;
        return;
    }
    seq_pat_no_calc((classEFFECT *)this, pData->seq0, pData->seq1, pData->seq2, pData->seq3,
                    RAND_STEP() >> 3, RAND_STEP() >> 6, 0);
    r = RAND_STEP() >> 9;
    mA = mpData->alpha;
    range = mpData->fade_range;
    if (range == 0) {
        mFade_flag = 0;
    } else {
        end = mA + range;
        if (end > 255) {
            end = 255;
            range = 255 - mA;
            if (range == 0) {
                mFade_flag = 0;
                goto alpha_done;
            }
        }
        mFade_flag = 1;
        if (mpData->fade_type) {
            mFade_type = 0;
            *(unsigned short *)&mFade_a2 = r & 0xfff;
            *(float *)&mFade_a4 = range;
        } else {
            mFade_type = 1;
            mFade_a2 = mA;
            mFade_a3 = end;
            mFade_a4 = range >> 3;
            if (!(unsigned char)(range >> 3)) {
                mFade_a4 = 1;
            }
            mA += r % range;
        }
    }
alpha_done:
    r_size = RAND_STEP();
    mRadius = mpData->radius + (r_size & (0xfff >> (12 - mpData->radius_bits)));
    size = mpData->size_range;
    if (size == 0) {
        mSize_flag = 0;
    } else {
        size_end = mRadius + size;
        if (size_end > 0xffff) {
            size_end = 0xffff;
            size = 0xffff - mRadius;
            if (size == 0) {
                mSize_flag = 0;
                goto size_done;
            }
        }
        mSize_flag = 1;
        if (mpData->size_type) {
            mSize_type = 0;
            mSize_aa = (r_size >> 12) & 0xfff;
            *(float *)&mSize_ac = size;
        } else {
            mSize_type = 1;
            mSize_aa = mRadius;
            mSize_ac = size_end;
            mSize_ae = size >> 3;
            if (!(unsigned short)(size >> 3)) {
                mSize_ae = 8;
            }
            mRadius += (r_size >> 12) % size;
        }
    }
size_done:
    mAngle = (pData->angle + ((0xfff >> (12 - pData->angle_bits)) & (RAND_STEP() >> 3))) & 0xfff;
    sceVu0CopyVector(mPos, pData->pos);
    sceVu0CopyVector(mPos_old, pData->pos);
    Vu0SubVector(mLine, pData->end_pos, pData->pos);
}

#endif
