// Recovered from c_efc03_src.cpp: efc_set_generator_sub_init_event at 0x17b7c0, 824 bytes.
// efc_set_generator_sub_init_event

#ifndef RECOVERED_EFC_SET_GENERATOR_SUB_INIT_EVENT_CPP
#define RECOVERED_EFC_SET_GENERATOR_SUB_INIT_EVENT_CPP

// classEFC_SET_GENERATOR_SUB::efc_set_generator_sub_init_event at 0x17b7c0,
// 824 bytes (c_efc03_src.icp). Initialises a plain sub generator from its main
// generator: status, the common sub setup (gives up when it fails), wind flag,
// start pattern, the two rotations and their speeds.

#include "include/vu0.h"

class classEFFECT;
struct EFC_PCKT_POLYGON;

struct EFC_SET_DATA_GENERATOR {
    unsigned char _pad_0[3];
    unsigned char seq0;            // +0x03
    unsigned char _pad_4[0x20 - 4];
    unsigned char seq_a;           // +0x20
    unsigned char seq_b;           // +0x21
    unsigned char seq2;            // +0x22
    unsigned char seq3;            // +0x23
    unsigned char _pad_24[4];
    unsigned char rot0_bits;       // +0x28
    unsigned char rot1_bits;       // +0x29
    unsigned char _pad_2a[0x35 - 0x2a];
    unsigned char wind_flag;       // +0x35
    unsigned char _pad_36[0x44 - 0x36];
    unsigned short rot0_spd;       // +0x44
    unsigned short rot1_spd;       // +0x46
};

class classEFC_SET_GENERATOR_MAIN {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;        // +0x10
    unsigned char _pad_12[0x24 - 0x12];
    unsigned short mRot0;          // +0x24
    unsigned short mRot1;          // +0x26
    unsigned char _pad_28[0x90 - 0x28];
    EFC_SET_DATA_GENERATOR * mpData; // +0x90
};

class classEFC_SET_GENERATOR_SUB {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;        // +0x10
    unsigned char _pad_12[0x24 - 0x12];
    unsigned short mRot0;          // +0x24
    unsigned short mRot1;          // +0x26
    unsigned char _pad_28[0x9e - 0x28];
    short mRot1_spd;               // +0x9e
    unsigned char _pad_a0[0xac - 0xa0];
    short mRot0_spd;               // +0xac
    void efc_set_generator_sub_init_event(classEFC_SET_GENERATOR_MAIN * pMain);
};

extern "C" int efc_set_generator_sub_init_common(classEFC_SET_GENERATOR_SUB *, classEFC_SET_GENERATOR_MAIN *, unsigned int, unsigned int, unsigned int, unsigned int);
extern "C" void seq_pat_no_calc(classEFFECT *, unsigned char, unsigned char, unsigned char, unsigned char, unsigned int, unsigned int, EFC_PCKT_POLYGON *);

extern unsigned int DAT_004ec274;
#define RAND_STEP() (DAT_004ec274 = \
    ((DAT_004ec274 << 1) + (DAT_004ec274 >> 31) + 1) ^ 0x873ca9e5u)

inline short ofs_calc(unsigned short ofs, unsigned short r)
{
    int v;

    if (!(ofs & 0xf000)) {
        if (ofs & 0x800) {
            v = -(short)(ofs & 0x7ff);
        } else {
            v = (short)(ofs & 0x7ff);
        }
        return v;
    } else {
        short t = (ofs & 0x7ff) + (r & (0xfff >> (12 - (ofs >> 12))));
        if (ofs & 0x800) {
            v = -t;
        } else {
            v = t;
        }
        return v;
    }
}

void classEFC_SET_GENERATOR_SUB::efc_set_generator_sub_init_event(classEFC_SET_GENERATOR_MAIN * pMain)
{
    EFC_SET_DATA_GENERATOR * pData = pMain->mpData;
    unsigned int r;

    mStatus = pMain->mStatus | 0x19;
    r = RAND_STEP();
    if (!efc_set_generator_sub_init_common(this, pMain, r, r >> 3, r >> 6, r >> 9)) {
        mStatus |= 0x8000;
        return;
    }
    if (pData->wind_flag) {
        mStatus |= 0x20;
    }
    r = RAND_STEP();
    seq_pat_no_calc((classEFFECT *)this, pData->seq_a, pData->seq_b, pData->seq2, pData->seq3,
                    r, r >> 3, 0);
    mRot0 = pMain->mRot0 + ((RAND_STEP() >> 6) & (0xfff >> (12 - pData->rot0_bits)));
    mRot1 = (pMain->mRot1 + ((RAND_STEP() >> 9) & (0xfff >> (12 - pData->rot1_bits)))) & 0xfff;
    mRot0_spd = ofs_calc(pData->rot0_spd, RAND_STEP());
    mRot1_spd = ofs_calc(pData->rot1_spd, RAND_STEP() >> 3);
}

#endif
