// Same-file build with a never-called double-maths stand-in function
// (zz_unit_double_state / *_unit_double_state, passed as --callee) that
// recreates the unit state where an earlier function of the original
// file did double maths (TOOLS.md section 6, a0/a1 rule). Approved by
// saeid on 2026-12-07.

struct SCR_BLOOD_ENTRY {
    float mPos[4];                 // +0x0
    int mParts_no;                 // +0x10
    unsigned char _pad_14[0x28 - 0x14];
    unsigned short mSize;          // +0x28
};

struct _SCRB_P_WK {
    _SCRB_P_WK *pNext;             // +0x0
    unsigned char _pad_4[0xc];
    int mParts_no;                 // +0x10
    unsigned char _pad_14;
    unsigned char mType;           // +0x15
    unsigned char _pad_16[2];
    int mNum;                      // +0x18
    unsigned char _pad_1c[4];
    float mPos[3];                 // +0x20
    float mSize;                   // +0x2c
};

class classSCR_BLOOD {
public:
    unsigned char _pad_0[0x30];
    _SCRB_P_WK *mpTop;             // +0x30
    int mParts_num;                // +0x34
    unsigned char _pad_38[4];
    int mUse;                      // +0x3c
    unsigned char _pad_40[0x2b1 - 0x40];
    unsigned char mFlag;           // +0x2b1
    _SCRB_P_WK *search_parts_no(SCR_BLOOD_ENTRY *pEntry, unsigned char type);
};

extern "C" double sqrt(double);

double zz_unit_double_state(double a, double b)
{
    return a * b;
}

_SCRB_P_WK *classSCR_BLOOD::search_parts_no(SCR_BLOOD_ENTRY *pEntry, unsigned char type)
{
    _SCRB_P_WK *pParts;
    _SCRB_P_WK *pParts_ret;
    float f0;
    float f1;
    int i;
    int n;

    if (mUse >= 4000) {
        mFlag |= 4;
        return 0;
    }
    pParts = mpTop;
    pParts_ret = 0;
    f1 = 100000000.0f;
    n = 0;
    for (i = 0; i < mParts_num; i++) {
        f0 = (pParts->mPos[0] - pEntry->mPos[0]) * (pParts->mPos[0] - pEntry->mPos[0]) +
             (pParts->mPos[1] - pEntry->mPos[1]) * (pParts->mPos[1] - pEntry->mPos[1]) +
             (pParts->mPos[2] - pEntry->mPos[2]) * (pParts->mPos[2] - pEntry->mPos[2]);
        if (f0 < 62500.0f && type == pParts->mType) {
            n += pParts->mNum;
            if (!(f1 <= f0) && pEntry->mParts_no == pParts->mParts_no) {
                f1 = f0;
                pParts_ret = pParts;
            }
        }
        if (pParts->pNext) {
            pParts = pParts->pNext;
        }
    }
    if (n >= 80) {
        mFlag |= 4;
        return 0;
    }
    if (pParts_ret) {
        f0 = sqrt(f1) + pEntry->mSize * 0.0883875f;
        if (pParts_ret->mSize < f0) {
            pParts_ret->mSize = f0;
        }
        return pParts_ret;
    }
    if (mParts_num >= 100) {
        mFlag |= 4;
    }
    return 0;
}
