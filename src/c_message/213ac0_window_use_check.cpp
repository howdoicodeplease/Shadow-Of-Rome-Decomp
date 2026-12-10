// Recovered from c_message.cpp: window_use_check at 0x213ac0, 232 bytes.
// window_use_check

#ifndef RECOVERED_WINDOW_USE_CHECK_CPP
#define RECOVERED_WINDOW_USE_CHECK_CPP

// classMESSAGE::window_use_check at 0x213ac0 (c_message.cpp).

struct tagMOJIDATAINFO {
    signed char mCode;              // +0x0
    unsigned char _pad_1;
    unsigned short mParam;          // +0x2
    unsigned char _pad_4;
    unsigned char mFlag;            // +0x5
};

class classMESSAGE {
public:
    unsigned char _pad_0[0x4f01];
    unsigned char mWindow_flag;     // +0x4f01
    int window_use_check(tagMOJIDATAINFO * pData);
};

#define IS_CTRL(p, c) (((p)->mFlag & 4) && (p)->mCode == (c))

int classMESSAGE::window_use_check(tagMOJIDATAINFO * pData)
{
    int ret;

    if (!pData) {
        return 0;
    }
    if (mWindow_flag & 4) {
        ret = 1;
    } else {
        ret = 0;
    }
    while (!IS_CTRL(pData, 1)) {
        if (IS_CTRL(pData, 25)) {
            pData++;
            if (!IS_CTRL(pData, 1)) {
                if (pData->mParam) {
                    return 1;
                }
                return 0;
            }
        } else if (IS_CTRL(pData, 16)) {
            return 0;
        }
        pData++;
    }
    return ret;
}

#endif
