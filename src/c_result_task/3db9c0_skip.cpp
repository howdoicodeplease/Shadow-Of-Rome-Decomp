// Recovered from c_result_task.cpp: skip at 0x3db9c0, 280 bytes.
// classRESULT_TASK::skip matched (group2)

#ifndef RECOVERED_SKIP_CPP
#define RECOVERED_SKIP_CPP

// classRESULT_TASK::skip at 0x3db9c0 (c_result_task.cpp).

class classPAPER {
public:
    int mX;                        // +0x0
    int mY;                        // +0x4
    int mX2;                       // +0x8
    int mY2;                       // +0xc
    unsigned char _pad_10[8];
    int mOfs_x;                    // +0x18
    int mOfs_y;                    // +0x1c
    unsigned char _pad_20[8];
    short m28;                     // +0x28
    unsigned short m2a;            // +0x2a
    unsigned char m2c;             // +0x2c
    unsigned char m2d;             // +0x2d
    unsigned char mNo;             // +0x2e
    unsigned char m2f;             // +0x2f
    unsigned char m30;             // +0x30
    unsigned char m31;             // +0x31
    unsigned char _pad_32[2];
};

class classRESULT_TASK {
public:
    unsigned char mRno0;           // +0x0
    unsigned char mRno1;           // +0x1
    unsigned char mRno2;           // +0x2
    unsigned char mRno3;           // +0x3
    unsigned char _pad_4[0x14 - 4];
    classPAPER mPaper[3];          // +0x14
    int mb0;                       // +0xb0
    unsigned char _pad_b4[0xd2 - 0xb4];
    unsigned short md2[(0x128 - 0xd2) / 2]; // +0xd2
    unsigned char m128;            // +0x128
    unsigned char m129;            // +0x129
    unsigned char _pad_12a;
    unsigned char m12b;            // +0x12b
    unsigned char _pad_12c[2];
    unsigned char m12e;            // +0x12e
    void skip(void);
};

extern int DAT_00552660;

extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

void classRESULT_TASK::skip(void)
{
    classPAPER * pPaper;
    int i;

    for (i = 0; i < m129 && i < 3; i++) {
        pPaper = &mPaper[i];
        pPaper->m2d = i;
        pPaper->mNo = pPaper->m2d;
        pPaper->m30 = i;
        pPaper->mX = i * 0x50000 + 0xf50000;
        pPaper->mY = i * 0x50000 + 0xfa0000;
        pPaper->mX2 = i * 0x50000 + 0xf50000;
        pPaper->mY2 = i * 0x50000 + 0xfa0000;
        pPaper->mOfs_x = 0;
        pPaper->mOfs_y = 0;
        pPaper->m28 = 0;
        pPaper->m2f = 0;
        pPaper->m2a = md2[pPaper->m30];
        pPaper->m31 = 0;
        pPaper->m2c = 2;
    }
    m12b = i;
    m128 = 0;
    if (mb0 < DAT_00552660) {
        mb0 = DAT_00552660;
        se_call(0x15000400, (unsigned int)this, 0, 0, 0, 0);
    }
    m12e |= 2;
    mRno2 = 3;
    mRno3 = 0;
}

#endif
