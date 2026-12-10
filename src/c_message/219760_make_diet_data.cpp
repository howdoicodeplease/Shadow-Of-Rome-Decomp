// Recovered from c_message.cpp: make_diet_data at 0x219760, 504 bytes.
// make_diet_data: exact with 3.0b50

#ifndef RECOVERED_MAKE_DIET_DATA_CPP
#define RECOVERED_MAKE_DIET_DATA_CPP

// classMESSDATA::make_diet_data at 0x219760 (c_message.cpp).

struct tagMOJIDATAINFO {
    signed char mCode;              // +0x0
    signed char mSub;               // +0x1
    unsigned short mParam;          // +0x2
    unsigned char mAttr;            // +0x4
    unsigned char mFlag;            // +0x5
};

struct tagMOJIDATAINFO_RICH {
    signed char mCode;              // +0x0
    signed char mSub;               // +0x1
    unsigned short mParam;          // +0x2
    unsigned char mAttr;            // +0x4
    unsigned char mFlag;            // +0x5
    unsigned char _pad_6[2];
};

class classMESSDATA {
public:
    int make_diet_data(tagMOJIDATAINFO * pDes_dat, tagMOJIDATAINFO_RICH * pSrc_dat, unsigned int data_num);
};

int classMESSDATA::make_diet_data(tagMOJIDATAINFO * pDes_dat, tagMOJIDATAINFO_RICH * pSrc_dat, unsigned int data_num)
{
    unsigned int num;

    if (!pDes_dat || !pSrc_dat) {
        return -1;
    }
    for (num = 0; num < data_num; num++) {
        pDes_dat->mCode = pSrc_dat->mCode;
        pDes_dat->mSub = pSrc_dat->mSub;
        pDes_dat->mParam = pSrc_dat->mParam;
        pDes_dat->mAttr = pSrc_dat->mAttr;
        pDes_dat++->mFlag = pSrc_dat++->mFlag;
    }
    return num;
}

#endif
