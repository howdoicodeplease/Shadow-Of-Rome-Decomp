// Recovered from c_efc0d.cpp: Set_cloud_generator_batch at 0x1d07c0, 212 bytes.
// Set_cloud_generator_batch matched (group2)

#ifndef RECOVERED_SET_CLOUD_GENERATOR_BATCH_CPP
#define RECOVERED_SET_CLOUD_GENERATOR_BATCH_CPP

// Set_cloud_generator_batch at 0x1d07c0 (c_efc0d.cpp).

struct CLOUD_GEN_TBL {
    unsigned short m0;
    unsigned short m2;             // +0x2
    unsigned short m4;
    unsigned short m6;             // +0x6
    unsigned char _pad_8[0x20 - 8];
};

class classEFC0D {
public:
    unsigned char _pad_0[16];
    unsigned short mFlag;          // +0x10
    unsigned char mR0;             // +0x12
    unsigned char mR1;             // +0x13
    unsigned char _pad_14[4];
    int * mpAnm;                   // +0x18
    unsigned char * mpAnm_cur;     // +0x1c
    unsigned int mColor;           // +0x20
    short mTimer;                  // +0x24
    unsigned char _pad_26[0x2a - 0x26];
    unsigned char mPat;            // +0x2a
    unsigned char _pad_2b;
    unsigned char m2c;             // +0x2c
    unsigned char _pad_2d[0x4a - 0x2d];
    short m4a;                     // +0x4a
    unsigned char _pad_4c[0x90 - 0x4c];
    CLOUD_GEN_TBL * mpTbl;         // +0x90
    short m94;                     // +0x94
    unsigned short m96;            // +0x96
    unsigned short m98;            // +0x98
    unsigned char _pad_9a[4];
    unsigned short mBatch;         // +0x9e
};

class classEFC_SYS_COMMON {
public:
    classEFC0D * call(unsigned long id);
};

extern classEFC_SYS_COMMON DAT_004e7490;
extern CLOUD_GEN_TBL DAT_00437ec0[];

unsigned int Set_cloud_generator_batch(unsigned int type, unsigned short batch)
{
    classEFC0D * pEfc;

    if ((pEfc = DAT_004e7490.call(0xd0010)) != 0) {
        pEfc->m4a = 0;
        pEfc->mpTbl = &DAT_00437ec0[type];
        pEfc->mBatch = batch;
        pEfc->mFlag |= 0x1e;
        pEfc->mpAnm_cur = (unsigned char *)&pEfc->mpAnm[pEfc->mpAnm[2]];
        pEfc->mPat = pEfc->mpAnm_cur[2];
        pEfc->mColor = 0x7f7f7f7f;
        pEfc->mR1 = 0;
        pEfc->mTimer = 0;
        pEfc->m2c = 0;
        pEfc->m94 = 1;
        pEfc->m96 = pEfc->mpTbl->m2;
        pEfc->m98 = pEfc->mpTbl->m6;
        return 1;
    }
    return 0;
}

#endif
