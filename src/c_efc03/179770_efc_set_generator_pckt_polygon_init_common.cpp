// Recovered from c_efc03.cpp: efc_set_generator_pckt_polygon_init_common at 0x179770, 680 bytes.
// inline_miner clean C

#ifndef RECOVERED_EFC_SET_GENERATOR_PCKT_POLYGON_INIT_COMMON_CPP
#define RECOVERED_EFC_SET_GENERATOR_PCKT_POLYGON_INIT_COMMON_CPP

// efc_set_generator_pckt_polygon_init_common at 0x179770

struct EFC_SET_DATA_GENERATOR {
    unsigned char _pad_0[4];
    unsigned short mAttr;           // +0x4
    unsigned char m6;               // +0x6
    unsigned char m7;               // +0x7
    unsigned int m8;                // +0x8
    unsigned char _pad_c[0x2c - 0xc];
    unsigned char m2c;              // +0x2c
    unsigned char _pad_2d[0x36 - 0x2d];
    unsigned short mCol_param;      // +0x36
    unsigned char _pad_38[0x3e - 0x38];
    unsigned short mCnt0;           // +0x3e
    unsigned short mCnt1;           // +0x40
    unsigned short mCnt2;           // +0x42
};

class classEFC_COL_ANM {
public:
    unsigned char mAttr;
    unsigned char mSpd;
    unsigned char mStep;
    unsigned char mNo;
    unsigned int *mpCol;
};

union EFC_RGBA {
    unsigned int mRgba;
    unsigned char mC[4];
};

struct EFC_PCKT_GEN_POLYGON {
    unsigned char _pad_0[6];
    unsigned char m6;               // +0x6
    unsigned char m7;               // +0x7
    classEFC_COL_ANM mAnm;          // +0x8
    unsigned char m10;              // +0x10
    unsigned char _pad_11;
    unsigned char m12;              // +0x12
    unsigned char m13;              // +0x13
    unsigned char _pad_14[4];
    EFC_RGBA mCol;                  // +0x18
    unsigned char _pad_1c[0x50 - 0x1c];
    unsigned char m50;              // +0x50
    unsigned char mFlag;            // +0x51
    short m52;                      // +0x52
    unsigned short m54;             // +0x54
    unsigned short m56;             // +0x56
    unsigned short m58;             // +0x58
    unsigned short m5a;             // +0x5a
};

class classEFC_SET_GENERATOR_MAIN {
public:
    unsigned char _pad_0[0x20];
    EFC_RGBA mCol;                  // +0x20
    unsigned char _pad_24[0x90 - 0x24];
    EFC_SET_DATA_GENERATOR *mpData; // +0x90
    unsigned char _pad_94[4];
    unsigned char m98;              // +0x98
    unsigned char m99;              // +0x99
    unsigned char _pad_9a[2];
    unsigned int *m9c;              // +0x9c

    void efc_set_generator_pckt_polygon_init_common(EFC_PCKT_GEN_POLYGON *pPckt, unsigned int Rand0, unsigned int Rand1, unsigned int Rand2, unsigned int Rand3);
};

static inline int col_anm_start(classEFC_COL_ANM *pAnm, unsigned short Param, unsigned int Rand)
{
    unsigned int mask;
    unsigned char type;

    type = (Param & 0xc000) >> 14;
    mask = 255 >> ((pAnm->mAttr & 0x30) >> 4);
    pAnm->mNo = 0;
    switch (type) {
    case 1:
        pAnm->mNo = Rand & (mask >> 1);
        break;
    case 2:
        pAnm->mNo = (mask >> 1) + 1 + (Rand & (mask >> 1));
        break;
    case 3:
        pAnm->mNo = Rand & mask;
        break;
    }
    return pAnm->mpCol[pAnm->mNo] & 0xffffff;
}

// 12-bit base, plus a random spread of (hi nibble) bits when it is set.
#define RAND_CNT(v, r) (((v) & 0xf000) ? (unsigned short)(((v) & 0xfff) + ((unsigned short)(r) & (0xfff >> (12 - ((v) >> 12))))) : (unsigned short)((v) & 0xfff))

void classEFC_SET_GENERATOR_MAIN::efc_set_generator_pckt_polygon_init_common(EFC_PCKT_GEN_POLYGON *pPckt, unsigned int Rand0, unsigned int Rand1, unsigned int Rand2, unsigned int Rand3)
{
    EFC_SET_DATA_GENERATOR *pData;
    classEFC_COL_ANM *pAnm;

    pData = mpData;
    pAnm = &pPckt->mAnm;
    if (pData->mAttr & 6)
        pPckt->mFlag |= 3;
    pPckt->m12 = pData->m6;
    pPckt->m13 = pData->m7;
    if (pData->mCol_param & 0x3000) {
        pAnm->mAttr = m98;
        pAnm->mSpd = m99;
        pAnm->mStep = pAnm->mAttr & 0xf;
        pAnm->mpCol = m9c;
        pAnm->mNo = 0;
        pPckt->mCol.mRgba = (pData->m8 & 0xff000000) | col_anm_start(pAnm, pData->mCol_param, Rand0);
    } else {
        pPckt->mCol.mRgba = mCol.mRgba;
    }
    pPckt->m10 = pData->m2c;
    pPckt->m6 = mCol.mC[3];
    pPckt->m7 = 0;
    pPckt->m56 = RAND_CNT(pData->mCnt0, Rand1);
    pPckt->m58 = RAND_CNT(pData->mCnt1, Rand2);
    pPckt->m5a = RAND_CNT(pData->mCnt2, Rand3);
    pPckt->m54 = pPckt->m56 + pPckt->m58 + pPckt->m5a + 128;
    if (pPckt->m56) {
        pPckt->m52 = 1;
        if (pPckt->m6 < pPckt->m56)
            pPckt->m50 = 1;
        else if (pPckt->m6 % pPckt->m56 == 0)
            pPckt->m50 = 0;
        else
            pPckt->m50 = 1;
        pPckt->mCol.mC[3] = pPckt->m7 = pPckt->m6 / pPckt->m56;
    } else {
        pPckt->m52 = pPckt->m58;
        pPckt->m50 = 2;
    }
}

#endif
