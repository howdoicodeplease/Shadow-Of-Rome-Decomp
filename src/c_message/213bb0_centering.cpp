// Recovered from c_message.cpp: centering at 0x213bb0, 376 bytes.
// inline_miner clean C

#ifndef RECOVERED_CENTERING_CPP
#define RECOVERED_CENTERING_CPP

// classMESSAGE::centering at 0x213bb0 (c_message.cpp).

struct FONT_PRIM_INFO {
    unsigned char _pad_0[5];
    unsigned char mSize;            // +0x05
    unsigned char _pad_6[6];
    unsigned short mPos_x;          // +0x0c
    unsigned short mPos_y;          // +0x0e
    unsigned char _pad_10[4];
    short mOfs_x;                   // +0x14
    short mOfs_y;                   // +0x16
};

class classMESSAGE {
public:
    unsigned char _pad_0[0x4f1e];
    short mCenter_x;                // +0x4f1e
    unsigned char _pad_4f20[0x4f38 - 0x4f20];
    short mPitch;                   // +0x4f38
    unsigned char _pad_4f3a[0x4f46 - 0x4f3a];
    short mCenter_ofs_x;            // +0x4f46
    short mCenter_ofs_y;            // +0x4f48
    FONT_PRIM_INFO * centering(FONT_PRIM_INFO * pStt, FONT_PRIM_INFO * pEnd);
};

FONT_PRIM_INFO * classMESSAGE::centering(FONT_PRIM_INFO * pStt, FONT_PRIM_INFO * pEnd)
{
    FONT_PRIM_INFO * pRet;
    int stt;
    int end;

    pRet = 0;
    if (pStt && pEnd && pStt <= pEnd) {
        stt = pStt->mPos_x;
        end = pEnd->mPos_x;
        end += (mPitch * ((pEnd->mSize & 0xf) << 4)) >> 3;
        mCenter_ofs_x = mCenter_x - ((end - stt) >> 1) - stt;
        mCenter_ofs_y = (pEnd->mPos_y - pStt->mPos_y) >> 1;
        for (pRet = pStt; pRet <= pEnd; pRet++) {
            pRet->mOfs_x = mCenter_ofs_x;
            pRet->mOfs_y = mCenter_ofs_y;
        }
    }
    return pRet;
}

#endif
