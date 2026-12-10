// Recovered from c_efc03_src.cpp: efc_set_polygon_init_event at 0x17d230, 676 bytes.
// polygon init event

#ifndef RECOVERED_EFC_SET_POLYGON_INIT_EVENT_CPP
#define RECOVERED_EFC_SET_POLYGON_INIT_EVENT_CPP

// Recovered from efc_set_polygon.cpp: classEFC_SET_POLYGON::
// efc_set_polygon_init_event at 0x17d230, 676 bytes. Sets up a polygon effect
// from its set data: status flags, colour animation, entry type, a random
// start pattern, the alpha fade (random start within the fade range) and
// the direction and position.

#include "include/vu0.h"

class classEFFECT;
struct EFC_PCKT_POLYGON;

struct EFC_SET_DATA_POLYGON {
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
    short z_ofs;                   // +0x24
    unsigned char _pad_26;
    unsigned char add_flag;        // +0x27
    short dir_x;                   // +0x28
    short dir_y;                   // +0x2a
    short dir_z;                   // +0x2c
    unsigned char _pad_2e[0x50 - 0x2e];
    unsigned short fade_range;     // +0x50
    unsigned short fade_type;      // +0x52
    unsigned char flag_54;         // +0x54
};

class classEFC_SET_POLYGON {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;        // +0x10
    unsigned char mAlpha_type;     // +0x12
    unsigned char mClut_no;        // +0x13
    unsigned char _pad_14[0x23 - 0x14];
    unsigned char mA;              // +0x23
    unsigned char _pad_24[4];
    short mZ_ofs;                  // +0x28
    unsigned char _pad_2a[0x48 - 0x2a];
    short mDir_x;                  // +0x48
    short mDir_y;                  // +0x4a
    short mDir_z;                  // +0x4c
    unsigned char mEntry_type;     // +0x4e
    unsigned char _pad_4f;
    sceVu0FVECTOR mPos;            // +0x50
    sceVu0FVECTOR mPos_old;        // +0x60
    unsigned char _pad_70[0x90 - 0x70];
    EFC_SET_DATA_POLYGON * mpData; // +0x90
    unsigned char _pad_94[0xa8 - 0x94];
    unsigned char mFade_flag;      // +0xa8
    unsigned char mFade_type;      // +0xa9
    unsigned char mFade_aa;        // +0xaa
    unsigned char mFade_ab;        // +0xab
    unsigned char mFade_ac;        // +0xac
    void efc_set_polygon_init_event(EFC_SET_DATA_POLYGON * pData);
};

extern "C" void set_color_animation(classEFC_SET_POLYGON *, unsigned int);
extern "C" void seq_pat_no_calc(classEFFECT *, unsigned char, unsigned char, unsigned char, unsigned char, unsigned int, unsigned int, EFC_PCKT_POLYGON *);

// Pseudo-random seed of the event effects, stepped in place as one assignment expression.
extern unsigned int DAT_004ec274;
#define RAND_STEP() (DAT_004ec274 = \
    ((DAT_004ec274 << 1) + (DAT_004ec274 >> 31) + 1) ^ 0x873ca9e5u)

void classEFC_SET_POLYGON::efc_set_polygon_init_event(EFC_SET_DATA_POLYGON * pData)
{
    unsigned int r;
    int range;
    int end;

    mpData = pData;
    mStatus = pData->status | 0x41;
    if (mStatus & 2) {
        mStatus |= 6;
    }
    mAlpha_type = pData->alpha_type;
    mClut_no = pData->clut_no;
    set_color_animation(this, RAND_STEP());
    mZ_ofs = pData->z_ofs;
    mEntry_type = pData->add_flag ? 22 : 6;
    if (pData->flag_54) {
        mStatus |= 0x100;
    }
    if (pData->flag_0e) {
        mStatus |= 0x400;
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
                goto done;
            }
        }
        mFade_flag = 1;
        if (mpData->fade_type) {
            mFade_type = 0;
            *(unsigned short *)&mFade_aa = r & 0xfff;
            *(float *)&mFade_ac = range;
        } else {
            mFade_type = 1;
            mFade_aa = mA;
            mFade_ab = end;
            mFade_ac = range >> 3;
            if (!(unsigned char)(range >> 3)) {
                mFade_ac = 1;
            }
            mA += r % range;
        }
    }
done:
    mDir_x = pData->dir_x;
    mDir_y = pData->dir_y;
    mDir_z = pData->dir_z;
    sceVu0CopyVector(mPos, pData->pos);
    sceVu0CopyVector(mPos_old, pData->pos);
}

#endif
