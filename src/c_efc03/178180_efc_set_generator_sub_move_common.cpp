// Recovered from c_efc03.cpp: efc_set_generator_sub_move_common at 0x178180, 1012 bytes.
// rodata 0x49e0e0; disp_check inline with uchar args; temp assigned inside the if condition

#ifndef RECOVERED_EFC_SET_GENERATOR_SUB_MOVE_COMMON_CPP
#define RECOVERED_EFC_SET_GENERATOR_SUB_MOVE_COMMON_CPP

struct EFC_DISP {
    unsigned char m0;
    unsigned char mAlpha;
};

class classEFC_SET_GENERATOR_SUB {
public:
    unsigned char _pad_0[0x10];
    unsigned short m10;             // +0x10
    unsigned char _pad_12[0xe];
    union {
        unsigned int mCol;          // +0x20
        unsigned char mRgba[4];
    };
    unsigned char _pad_24[8];
    int mMode;                      // +0x2c
    unsigned char _pad_30[8];
    EFC_DISP *pDisp;                // +0x38
    unsigned char _pad_3c[0x90 - 0x3c];
    unsigned short mTimer;          // +0x90
    unsigned short mLife;           // +0x92
    unsigned char mAlpha_max;       // +0x94
    unsigned char mAlpha_add;       // +0x95
    unsigned short mIn_time;        // +0x96
    unsigned short mKeep_time;      // +0x98
    unsigned short mOut_time;       // +0x9a
    unsigned char mDisp_flag;       // +0x9c
    unsigned char mDisp_flag2;      // +0x9d
    unsigned char _pad_9e[2];
    unsigned char mAttr;            // +0xa0
    unsigned char mSpd;             // +0xa1
    signed char mStep;              // +0xa2
    unsigned char mNo;              // +0xa3
    unsigned int *mpCol;            // +0xa4
    unsigned char mFlag;            // +0xa8

    unsigned int efc_set_generator_sub_move_common(void);
};

extern unsigned int DAT_004ea16c;
extern unsigned char DAT_004e74a5;
extern "C" void vertex_move__11classEFFECTFUi(void *, unsigned int);

static inline int disp_check(unsigned char f1, unsigned char f2)
{
    if (f1) {
        if (DAT_004ea16c & 0x40000000) {
            if (f1 & 2) return 0;
        } else {
            if (f1 & 1) return 0;
        }
    }
    if (f2) {
        if (!(unsigned char)~(f2 | DAT_004e74a5)) return 0;
    }
    return 1;
}

#define ALPHA mRgba[3]

unsigned int classEFC_SET_GENERATOR_SUB::efc_set_generator_sub_move_common(void)
{
    int temp;
    int disp;

    switch ((unsigned char)mMode) {
    case 0:
        if ((temp = ALPHA + mAlpha_add) < mAlpha_max) {
            ALPHA = temp;
        } else {
            ALPHA = mAlpha_max;
            mTimer = mKeep_time;
            mMode = 2;
        }
        break;
    case 1:
        if (++mTimer == mIn_time) {
            ALPHA = mAlpha_max;
            mTimer = mKeep_time;
            mMode = 2;
        } else {
            temp = mAlpha_max * mTimer / mIn_time;
            if (temp < mAlpha_max) {
                ALPHA = temp;
            } else {
                ALPHA = mAlpha_max;
                mTimer = mKeep_time;
                mMode = 2;
            }
        }
        break;
    case 2:
        if (mTimer) {
            mTimer--;
            break;
        }
        if ((mTimer = mOut_time) == 0) {
            mMode = 5;
            break;
        }
        mAlpha_max = ALPHA;
        mAlpha_add = 1;
        if (ALPHA < mOut_time) {
            mMode = 4;
            break;
        }
        if (ALPHA % mOut_time == 0)
            mMode = 3;
        else
            mMode = 4;
        mAlpha_add = ALPHA / mOut_time;
        break;
    case 3:
        if (ALPHA <= mAlpha_add) return 0;
        ALPHA -= mAlpha_add;
        break;
    case 4:
        if (--mTimer == 0) return 0;
        temp = mAlpha_max * mTimer / mOut_time;
        if (temp == 0) return 0;
        ALPHA = temp;
        break;
    case 5:
        break;
    }
    if (--mLife == 0) return 0;
    if (disp_check(mDisp_flag, mDisp_flag2))
        m10 |= 1;
    else
        m10 &= ~1;
    disp = (mAttr & 0x40) != 0;
    if (disp) {
        if (--mStep <= 0) {
            unsigned int no = mNo + mSpd;
            unsigned int mask = 255 >> ((mAttr & 0x30) >> 4);
            if (mask < no) {
                if (mAttr & 0x80) {
                    no = no - mask - 1;
                } else {
                    no = mask;
                    mAttr &= ~0x40;
                }
            }
            mNo = no;
            mStep = mAttr & 0xf;
        }
        mCol = (mCol & 0xff000000) | (mpCol[mNo] & 0xffffff);
    }
    if (mFlag & 0x80) {
        if (!((mFlag & 8) >> 3)) pDisp->mAlpha = ALPHA;
        vertex_move__11classEFFECTFUi(this, 1);
    }
    return 1;
}

#endif
