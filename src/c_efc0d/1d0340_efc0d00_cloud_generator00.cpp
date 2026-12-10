// Recovered from c_efc0d.cpp: efc0d00_cloud_generator00 at 0x1d0340, 348 bytes.
// efc0d00_cloud_generator00

#ifndef RECOVERED_EFC0D00_CLOUD_GENERATOR00_CPP
#define RECOVERED_EFC0D00_CLOUD_GENERATOR00_CPP

// classEFC0D::efc0d00_cloud_generator00 at 0x1d0340 (348 bytes, c_efc0d.cpp).

struct CLOUD_GEN_TBL {
    unsigned short m0;
    unsigned short m2;             // +0x2
    unsigned short m4;             // +0x4
    unsigned short m6;             // +0x6
    unsigned short m8;             // +0x8
};

class classEFC0D {
public:
    unsigned char _pad_0[0x4a];
    unsigned short m4a;            // +0x4a
    unsigned char _pad_4c[0x90 - 0x4c];
    CLOUD_GEN_TBL * mpTbl;         // +0x90
    unsigned short m94;            // +0x94
    unsigned short m96;            // +0x96
    unsigned short m98;            // +0x98
    unsigned char _pad_9a[4];
    unsigned short mBatch;         // +0x9e
    void efc0d00_cloud_generator00(void);
    void cloud_piece_init(void);
};

class classEFC_SYS_COMMON {
public:
    classEFC0D * call(unsigned long id);
};

extern classEFC_SYS_COMMON DAT_004e7490;

void classEFC0D::efc0d00_cloud_generator00(void)
{
    unsigned short i;
    unsigned short n;
    CLOUD_GEN_TBL * pTbl;
    classEFC0D * pEfc;

    for (i = 0; i < mBatch; i++) {
        switch (m94) {
        case 0:
            if (--m96 == 0) {
                m94 = 1;
                m96 = mpTbl->m2;
                m98 = mpTbl->m6;
            }
            break;
        case 1:
            if (--m98 == 0) {
                pTbl = mpTbl;
                n = mBatch - i;
                if ((pEfc = DAT_004e7490.call(0x10d0010)) != 0) {
                    pEfc->m4a = pTbl->m8;
                    pEfc->mpTbl = pTbl;
                    pEfc->mBatch = n;
                    pEfc->cloud_piece_init();
                }
                m98 = mpTbl->m6;
            }
            if (--m96 == 0) {
                m94 = 0;
                m96 = mpTbl->m4;
            }
            break;
        }
    }
    mBatch = 1;
}

#endif
