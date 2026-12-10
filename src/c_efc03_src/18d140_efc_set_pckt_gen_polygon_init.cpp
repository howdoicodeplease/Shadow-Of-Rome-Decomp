// Recovered from c_efc03_src.cpp: efc_set_pckt_gen_polygon_init at 0x18d140, 876 bytes.

// Recovered from c_efc03_src.cpp: efc_set_pckt_gen_polygon_init at 0x18d140, 876 bytes.
// Same fix as twin 0x185e80 (DeepSeek): RAND_STEP split with the second seq0 read between the add chain and the xor

#ifndef RECOVERED_EFC_SET_PCKT_GEN_POLYGON_INIT_CPP
#define RECOVERED_EFC_SET_PCKT_GEN_POLYGON_INIT_CPP

// classEFC_SET_GENERATOR_MAIN::efc_set_pckt_gen_polygon_init at
// 0x18d140, 876 bytes (c_efc03_src.icp). Initialises one plain polygon packet
// of a packet generator: the common polygon setup, the start pattern (type 5
// takes all four sequence bytes), the two rotations and their speeds.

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
    unsigned char _pad_2a[0x44 - 0x2a];
    unsigned short rot0_spd;       // +0x44
    unsigned short rot1_spd;       // +0x46
};

struct EFC_PCKT_GEN_POLYGON {
    unsigned char _pad_0[0x1c];
    short rot0;                    // +0x1c
    short rot1;                    // +0x1e
    unsigned char _pad_20[0x51 - 0x20];
    unsigned char flag;            // +0x51
    unsigned char _pad_52[0x5c - 0x52];
    short rot0_spd;                // +0x5c
    short rot1_spd;                // +0x5e
};

class classEFC_SET_GENERATOR_MAIN {
public:
    unsigned char _pad_0[3];
    unsigned char mType;           // +0x03
    unsigned char _pad_4[0x24 - 4];
    unsigned short mRot0;          // +0x24
    unsigned short mRot1;          // +0x26
    unsigned char _pad_28[0x90 - 0x28];
    EFC_SET_DATA_GENERATOR * mpData; // +0x90
    void efc_set_pckt_gen_polygon_init(EFC_PCKT_GEN_POLYGON * pPckt);
};

extern "C" void efc_set_generator_pckt_polygon_init_common(classEFC_SET_GENERATOR_MAIN *, EFC_PCKT_GEN_POLYGON *, unsigned int, unsigned int, unsigned int, unsigned int);
extern "C" void seq_pat_no_calc(classEFFECT *, unsigned char, unsigned char, unsigned char, unsigned char, unsigned int, unsigned int, EFC_PCKT_POLYGON *);

extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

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

inline void pat_set(classEFC_SET_GENERATOR_MAIN * pMain, EFC_PCKT_GEN_POLYGON * pPckt,
    unsigned char s0, unsigned char s1, unsigned char s2, unsigned char s3)
{
    unsigned int r = RAND_STEP();
    seq_pat_no_calc((classEFFECT *)pMain, s0, s1, s2, s3, r, r >> 3, (EFC_PCKT_POLYGON *)pPckt);
}

static inline void pat_set1(classEFC_SET_GENERATOR_MAIN *pMain, EFC_PCKT_GEN_POLYGON *pPckt, unsigned char s, EFC_SET_DATA_GENERATOR *pData)
{
    unsigned int r = RAND_STEP();
    seq_pat_no_calc((classEFFECT *)pMain, s, s, pData->seq2, pData->seq3, r, r >> 3, (EFC_PCKT_POLYGON *)pPckt);
}

void classEFC_SET_GENERATOR_MAIN::efc_set_pckt_gen_polygon_init(EFC_PCKT_GEN_POLYGON * pPckt)
{
    EFC_SET_DATA_GENERATOR * pData = mpData;
    unsigned int r;

    pPckt->flag = 12;
    r = RAND_STEP();
    efc_set_generator_pckt_polygon_init_common(this, pPckt, r, r >> 3, r >> 6, r >> 9);
    if ((mType & 0xf) == 5) {
        { unsigned int r = RAND_STEP(); seq_pat_no_calc((classEFFECT *)this, pData->seq_a, pData->seq_b, pData->seq2, pData->seq3, r, r >> 3, (EFC_PCKT_POLYGON *)pPckt); }
    } else {
        { unsigned int r = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1);
          unsigned char s2 = pData->seq0;
          r = r ^ 0x873ca9e5u; DAT_004ec270 = r;
          seq_pat_no_calc((classEFFECT *)this, s2, s2, pData->seq2, pData->seq3, r, r >> 3, (EFC_PCKT_POLYGON *)pPckt); }
    }
    pPckt->rot0 = mRot0 + ((RAND_STEP() >> 6) & (0xfff >> (12 - pData->rot0_bits)));
    pPckt->rot1 = (mRot1 + ((RAND_STEP() >> 9) & (0xfff >> (12 - pData->rot1_bits)))) & 0xfff;
    pPckt->rot0_spd = ofs_calc(pData->rot0_spd, RAND_STEP() >> 3);
    pPckt->rot1_spd = ofs_calc(pData->rot1_spd, RAND_STEP() >> 6);
}

#endif
