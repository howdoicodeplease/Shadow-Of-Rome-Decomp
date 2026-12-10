// Recovered from c_efc03.cpp: efc_set_generator_sub_init_common at 0x178580, 844 bytes.
// small clean C

// classEFC_SET_GENERATOR_SUB::efc_set_generator_sub_init_common  0x178580  (844 bytes)
// Common part of a generator sub-effect's set-up: copies the shared fields
// from the main generator, starts the colour animation, allocates the
// vertex buffer for strip primitives (type 3, picking the strip kind from
// the data's strip bits), and draws the three random counts (each an
// optional random spread on top of a 12-bit base) that drive emission.
// Returns 0 when the vertex buffer cannot be had, else 1.

#ifndef RECOVERED_EFC_SET_GENERATOR_SUB_INIT_COMMON_CPP
#define RECOVERED_EFC_SET_GENERATOR_SUB_INIT_COMMON_CPP

struct EFC_SET_DATA_GENERATOR {
    unsigned char _pad_0[4];
    unsigned short mAttr;           // +0x4
    unsigned char _pad_6[7];
    unsigned char mD;               // +0xd
    unsigned char mAdd_flag;        // +0xe
    unsigned char mF;               // +0xf
    unsigned char _pad_10[0x2d - 0x10];
    unsigned char mStrip;           // +0x2d
    unsigned char _pad_2e[0x3e - 0x2e];
    unsigned short mCnt0;           // +0x3e
    unsigned short mCnt1;           // +0x40
    unsigned short mCnt2;           // +0x42
};

class classEFFECT {
public:
    unsigned char _pad_0[0x10];
    unsigned short mAttr;           // +0x10
    unsigned char m12;              // +0x12
    unsigned char m13;              // +0x13
    unsigned char _pad_14[0x23 - 0x14];
    unsigned char mAlpha;           // +0x23
    unsigned char _pad_24[4];
    short m28;                      // +0x28
    unsigned char _pad_2a;
    unsigned char m2b;              // +0x2b
    int m2c;                        // +0x2c
    unsigned char _pad_30[4];
    unsigned int m34;               // +0x34
    unsigned char _pad_38[4];
    unsigned int m3c;               // +0x3c
    unsigned char _pad_40[0x4e - 0x40];
    unsigned char mPrim;            // +0x4e
    unsigned char m4f;              // +0x4f
    unsigned char _pad_50[0x90 - 0x50];
    unsigned int vertex_malloc(unsigned int);
};

class classEFC_SET_GENERATOR_MAIN : public classEFFECT {
public:
    EFC_SET_DATA_GENERATOR *mpData; // +0x90
};

class classEFC_SET_GENERATOR_SUB : public classEFFECT {
public:
    short m90;                      // +0x90
    unsigned short m92;             // +0x92
    unsigned char m94;              // +0x94
    unsigned char m95;              // +0x95
    unsigned short m96;             // +0x96
    unsigned short m98;             // +0x98
    unsigned short m9a;             // +0x9a
    unsigned char m9c;              // +0x9c
    unsigned char m9d;              // +0x9d
    unsigned char _pad_9e[10];
    // bits 0-1 strip type, 2 flip, 3 no alpha, 4-6 division, 7 on.
    unsigned char mStrip;           // +0xa8

    void set_color_animation(classEFC_SET_GENERATOR_MAIN *pMain, unsigned int Rand);
    unsigned int efc_set_generator_sub_init_common(classEFC_SET_GENERATOR_MAIN *pMain, unsigned int Rand0, unsigned int Rand1, unsigned int Rand2, unsigned int Rand3);
};

// 12-bit base, plus a random spread of (hi nibble) bits when it is set.
#define RAND_CNT(v, r) (((v) & 0xf000) ? (unsigned short)(((v) & 0xfff) + ((unsigned short)(r) & (0xfff >> (12 - ((v) >> 12))))) : (unsigned short)((v) & 0xfff))

unsigned int classEFC_SET_GENERATOR_SUB::efc_set_generator_sub_init_common(classEFC_SET_GENERATOR_MAIN *pMain, unsigned int Rand0, unsigned int Rand1, unsigned int Rand2, unsigned int Rand3)
{
    EFC_SET_DATA_GENERATOR *pData;

    pData = pMain->mpData;
    m34 = pMain->m34;
    m2b = pMain->m2b;
    m3c = pMain->m3c;
    m4f = pMain->m4f;
    if (pData->mAttr & 6)
        mAttr |= 6;
    if (pData->mAdd_flag)
        mAttr |= 0x400;
    m12 = pMain->m12;
    m13 = pMain->m13;
    set_color_animation(pMain, Rand0);
    m28 = pMain->m28;
    if ((mPrim = pMain->mPrim) == 3) {
        mStrip = pData->mStrip | 0x80;
        switch (mStrip & 3) {
        case 0:
            mPrim = ((mStrip & 4) >> 2) ? 18 : 3;
            break;
        case 1:
            mPrim = ((mStrip & 4) >> 2) ? 19 : 16;
            break;
        default:
            mPrim = ((mStrip & 4) >> 2) ? 20 : 5;
            break;
        }
        if (!vertex_malloc(mPrim | ((unsigned char)(((mStrip & 0x70) >> 4) * 2 + 4) << 8) | ((unsigned char)(((mStrip & 8) >> 3) ? 0 : mAlpha) << 16)))
            return 0;
    }
    m9c = pData->mD;
    m9d = pData->mF;
    m94 = mAlpha;
    m95 = 0;
    m96 = RAND_CNT(pData->mCnt0, Rand1);
    m98 = RAND_CNT(pData->mCnt1, Rand2);
    m9a = RAND_CNT(pData->mCnt2, Rand3);
    m92 = m96 + m98 + m9a + 128;
    if (m96) {
        m90 = 1;
        if (m94 < m96)
            m2c = 1;
        else if (m94 % m96 == 0)
            m2c = 0;
        else
            m2c = 1;
        mAlpha = m95 = m94 / m96;
    } else {
        m90 = m98;
        m2c = 2;
    }
    return 1;
}

#endif
