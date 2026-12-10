// Recovered from c_message.cpp: spbg_letter_num_get at 0x2139f0, 208 bytes.
// spbg_letter_num_get

#ifndef RECOVERED_SPBG_LETTER_NUM_GET_CPP
#define RECOVERED_SPBG_LETTER_NUM_GET_CPP

// classMESSAGE::spbg_letter_num_get at 0x2139f0 (c_message.cpp).

struct tagMOJIDATAINFO {
    signed char mCode;              // +0x0
    unsigned char _pad_1;
    unsigned short mParam;          // +0x2
    unsigned char _pad_4;
    unsigned char mFlag;            // +0x5
};

class classMESSAGE {
public:
    unsigned char spbg_letter_num_get(tagMOJIDATAINFO * pData);
};

#define IS_CTRL(p, c) (((p)->mFlag & 4) && (p)->mCode == (c))

unsigned char classMESSAGE::spbg_letter_num_get(tagMOJIDATAINFO * pData)
{
    int cnt;

    cnt = 0;
    for (;; pData++) {
        if (IS_CTRL(pData, 1)) {
            cnt = 0;
            break;
        }
        if (IS_CTRL(pData, 59)) {
            cnt = 0;
            break;
        }
        if (IS_CTRL(pData, 60)) {
            cnt = 0;
            break;
        }
        if (IS_CTRL(pData, 64)) {
            break;
        }
        if (!(pData->mFlag & 4)) {
            cnt++;
            if (cnt >= 255) {
                cnt = 0;
                break;
            }
        }
    }
    return cnt;
}

#endif
