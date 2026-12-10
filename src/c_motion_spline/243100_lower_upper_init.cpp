// Recovered from c_motion_spline.cpp: lower_upper_init at 0x243100, 192 bytes.
// lower_upper_init matched (group2)

#ifndef RECOVERED_LOWER_UPPER_INIT_CPP
#define RECOVERED_LOWER_UPPER_INIT_CPP

// classMOTION_SPLINE::lower_upper_init at 0x243100 (c_motion_spline.cpp).

struct _JNT_WK {
    unsigned char _pad_0[0xd6];
    unsigned short mFlag;      // +0xd6
    unsigned char _pad_d8[0xe0 - 0xd8];
};

class classMODEL {
public:
    unsigned char _pad_0[0x6a];
    unsigned short mJnt_num;   // +0x6a
    unsigned char _pad_6c[0x80 - 0x6c];
    _JNT_WK * mpJnt;           // +0x80
};

class classMOTION_SPLINE {
public:
    unsigned char _pad_0[0x50];
    classMODEL * mpModel;      // +0x50
    void lower_upper_init(unsigned long lower_flg, unsigned long upper_flg);
};

void classMOTION_SPLINE::lower_upper_init(unsigned long lower_flg, unsigned long upper_flg)
{
    unsigned long mask;
    classMODEL * pModel;
    _JNT_WK * pJnt;
    int i;

    pModel = mpModel;
    for (i = 0; i < pModel->mJnt_num; i++) {
        pJnt = &pModel->mpJnt[i];
        pJnt->mFlag &= ~4;
        pJnt->mFlag &= ~2;
    }
    for (i = 0; i < pModel->mJnt_num; i++) {
        pJnt = &pModel->mpJnt[i];
        mask = 1L << i;
        if (lower_flg & mask) {
            pJnt->mFlag |= 4;
        }
        if (upper_flg & mask) {
            pJnt->mFlag |= 2;
        }
    }
}

#endif
