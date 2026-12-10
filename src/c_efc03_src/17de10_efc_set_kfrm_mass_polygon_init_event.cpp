// Recovered from c_efc03_src.cpp: efc_set_kfrm_mass_polygon_init_event at 0x17de10, 2200 bytes.
// efc kfrm mass polygon init (event)

#ifndef RECOVERED_EFC_SET_KFRM_MASS_POLYGON_INIT_EVENT_CPP
#define RECOVERED_EFC_SET_KFRM_MASS_POLYGON_INIT_EVENT_CPP

// classEFC_SET_GENERATOR_MAIN::efc_set_kfrm_mass_polygon_init_event at 0x17de10,
// 2200 bytes. Initialises one keyframed mass-polygon packet: the common
// polygon setup, a random start pattern, rotation and rotation speed, a
// random position inside the generator box, the two keyframe start frames
// (each picked at random from one of ten sub-ranges of its frame span),
// the keyframe parameters, and the fall speed along the spread direction.
#include "include/vu0.h"

class classEFFECT;
struct EFC_PCKT_POLYGON;
struct EFC_PCKT_GEN_POLYGON;

struct SPAIR { short a, b; };
struct FPAIR { float a, b; };
struct KFRM_PARAM {
    SPAIR s0;
    SPAIR s1;
    FPAIR f;
};

struct EFC_SET_DATA_GENERATOR {
    unsigned char _pad_0[3];
    unsigned char seq0;            // +0x03
    unsigned char _pad_4[0x22 - 4];
    unsigned char seq2;            // +0x22
    unsigned char seq3;            // +0x23
    unsigned char _pad_24[4];
    unsigned char frm_type;        // +0x28
    unsigned char rot_bits;        // +0x29
    unsigned char _pad_2a[0x35 - 0x2a];
    unsigned char wind_flag;       // +0x35
    unsigned char _pad_36[0x46 - 0x36];
    unsigned short rot_spd;        // +0x46
    float box_x;                   // +0x48
    float box_y;                   // +0x4c
    float box_z;                   // +0x50
    unsigned short spread_x;       // +0x54
    unsigned short spread_y;       // +0x56
    float spd;                     // +0x58
    float spd_rand;                // +0x5c
    union {
        unsigned short frm[2];     // +0x60
        KFRM_PARAM kfrm;           // +0x60
    };
};

struct EFC_PCKT_KFRM_MASS_POLYGON {
    unsigned char _pad_0[0x1e];
    short rot;                     // +0x1e
    sceVu0FVECTOR pos;             // +0x20
    sceVu0FVECTOR spd;             // +0x30
    sceVu0FVECTOR add;             // +0x40
    unsigned char _pad_50;
    unsigned char flag;            // +0x51
    unsigned char _pad_52[0x5e - 0x52];
    short rot_spd;                 // +0x5e
    unsigned char frame[2];        // +0x60
    unsigned char _pad_62[0x70 - 0x62];
    KFRM_PARAM kfrm;               // +0x70
};

class classEFC_SET_GENERATOR_MAIN {
public:
    unsigned char _pad_0[0x26];
    unsigned short mRot;           // +0x26
    unsigned char _pad_28[0x48 - 0x28];
    short mDir_x;                  // +0x48
    short mDir_y;                  // +0x4a
    unsigned char _pad_4c[4];
    sceVu0FVECTOR mPos;            // +0x50
    unsigned char _pad_60[0x90 - 0x60];
    EFC_SET_DATA_GENERATOR * mpData; // +0x90
    void efc_set_kfrm_mass_polygon_init_event(EFC_PCKT_KFRM_MASS_POLYGON * pPckt, unsigned int Mat_flag);
};

extern float DAT_004272f0[64];
extern sceVu0FVECTOR DAT_004e74e0;

extern "C" void efc_set_generator_pckt_polygon_init_common(classEFC_SET_GENERATOR_MAIN *, EFC_PCKT_GEN_POLYGON *, unsigned int, unsigned int, unsigned int, unsigned int);
extern "C" void seq_pat_no_calc(classEFFECT *, unsigned char, unsigned char, unsigned char, unsigned char, unsigned int, unsigned int, EFC_PCKT_POLYGON *);
extern "C" void Vu0_make_matrix_YXZ(void *, short *);

extern unsigned int DAT_004ec274;
#define RAND_STEP() (DAT_004ec274 = \
    ((DAT_004ec274 << 1) + (DAT_004ec274 >> 31) + 1) ^ 0x873ca9e5u)

#define SPR_OFS   ((float *)0x70000000)
#define SPR_ROT   ((float (*)[4])0x70000200)
#define SPR_MAT   ((float (*)[4])0x70000240)
#define SPR_ANGLE ((short *)0x70000280)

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

inline unsigned short frame_range(EFC_SET_DATA_GENERATOR * pData, unsigned char type, unsigned char no)
{
    unsigned short w = pData->frm[no];
    unsigned char lo = w & 0x3f;
    unsigned char hi = (w >> 8) & 0x7f;
    unsigned short min, max; min = max = 0;

    switch (type) {
    case 1: max = lo >> 1; break;
    case 2: min = lo >> 1; max = lo; break;
    case 3: min = lo; max = lo + ((hi - lo) >> 1); break;
    case 4: min = lo + ((hi - lo) >> 1); max = hi; break;
    case 5: max = lo; break;
    case 6: min = lo >> 1; max = lo + ((hi - lo) >> 1); break;
    case 7: min = lo; max = hi; break;
    case 8: max = lo + ((hi - lo) >> 1); break;
    case 9: min = lo >> 1; max = hi; break;
    case 10: max = hi; break;
    }
    return min | (max << 8);
}

void classEFC_SET_GENERATOR_MAIN::efc_set_kfrm_mass_polygon_init_event(EFC_PCKT_KFRM_MASS_POLYGON * pPckt, unsigned int Mat_flag)
{
    EFC_SET_DATA_GENERATOR * pData = mpData;
    float * pFrnd = DAT_004272f0;
    unsigned int ctr;
    unsigned short r;
    unsigned short a;

    pPckt->flag = 0;
    efc_set_generator_pckt_polygon_init_common(this, (EFC_PCKT_GEN_POLYGON *)pPckt,
        RAND_STEP(), RAND_STEP() >> 3, RAND_STEP() >> 6, RAND_STEP() >> 9);
    seq_pat_no_calc((classEFFECT *)this, pData->seq0, pData->seq0, pData->seq2, pData->seq3,
                    RAND_STEP(), RAND_STEP() >> 3, (EFC_PCKT_POLYGON *)pPckt);
    pPckt->rot = (mRot + ((RAND_STEP() >> 6) & (0xfff >> (12 - pData->rot_bits)))) & 0xfff;
    r = RAND_STEP() >> 9;
    pPckt->rot_spd = ofs_calc(pData->rot_spd, r);
    sceVu0CopyVector(pPckt->pos, mPos);
    pPckt->pos[0] += pData->box_x * (2.0f * pFrnd[(RAND_STEP() >> 3) & 0x3f] - 1.0f);
    pPckt->pos[1] += pData->box_y * (2.0f * pFrnd[(RAND_STEP() >> 6) & 0x3f] - 1.0f);
    pPckt->pos[2] += pData->box_z * (2.0f * pFrnd[(RAND_STEP() >> 9) & 0x3f] - 1.0f);
    for (ctr = 0; ctr < 2; ctr++) {
        unsigned char type = ctr == 0 ? pData->frm_type & 0xf : (pData->frm_type >> 4) & 0xf;
        if (type) {
            unsigned short range = frame_range(pData, type, ctr);
            unsigned int frame0 = range & 0xff;
            unsigned int frame1 = ((unsigned int)range >> 8) & 0xff;
            if (frame0 < frame1) {
                pPckt->frame[ctr] = frame0 + RAND_STEP() % (frame1 - frame0);
            } else {
                pPckt->frame[ctr] = 0;
            }
        } else {
            pPckt->frame[ctr] = 0;
        }
    }
    {
        short a0 = pData->kfrm.s0.a, a1 = pData->kfrm.s0.b;
        pPckt->kfrm.s0.a = a0; pPckt->kfrm.s0.b = a1;
    }
    {
        short a0 = pData->kfrm.s1.a, a1 = pData->kfrm.s1.b;
        pPckt->kfrm.s1.a = a0; pPckt->kfrm.s1.b = a1;
    }
    {
        float a0 = pData->kfrm.f.a, a1 = pData->kfrm.f.b;
        pPckt->kfrm.f.a = a0; pPckt->kfrm.f.b = a1;
    }

    r = RAND_STEP() >> 3;
    a = pData->spread_x;
    if (!(a & 0xf000)) {
        a = a & 0xfff;
    } else {
        a = (a & 0xfff) + (r & (0xfff >> (12 - (a >> 12))));
    }
    SPR_ANGLE[0] = mDir_x + a;
    r = RAND_STEP() >> 6;
    a = pData->spread_y;
    if (!(a & 0xf000)) {
        a = a & 0xfff;
    } else {
        a = (a & 0xfff) + (r & (0xfff >> (12 - (a >> 12))));
    }
    SPR_ANGLE[1] = mDir_y + a;
    SPR_ANGLE[2] = 0;
    Vu0_make_matrix_YXZ(SPR_ROT, SPR_ANGLE);
    Vu0SetVectorXYZ1(SPR_OFS, 0.0f, 0.0f, 1.0f);
    SPR_OFS[3] = 0.0f;
    sceVu0ApplyMatrix(SPR_OFS, SPR_ROT, SPR_OFS);
    if (Mat_flag) {
        sceVu0ApplyMatrix(SPR_OFS, SPR_MAT, SPR_OFS);
    }
    sceVu0CopyVector(pPckt->spd, SPR_OFS);
    pPckt->add[0] = pPckt->add[2] = pPckt->add[3] = 0.0f;
    pPckt->add[1] = -(pData->spd + pData->spd_rand * pFrnd[(RAND_STEP() >> 9) & 0x3f]);
    if (pData->wind_flag) {
        Vu0AddVector(pPckt->add, pPckt->add, DAT_004e74e0);
    }
}

#endif
