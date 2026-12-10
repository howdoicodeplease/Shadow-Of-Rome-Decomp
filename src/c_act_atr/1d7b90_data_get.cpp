// Recovered from c_act_atr.cpp: data_get at 0x1d7b90, 232 bytes.
// inline_miner clean C

#ifndef RECOVERED_DATA_GET_CPP
#define RECOVERED_DATA_GET_CPP

// classACT_ATR::data_get (0x1d7b90)

struct ACT_ATR_PARAM {
    unsigned char mId;              // +0x00
    unsigned char mType;            // +0x01
    unsigned char _pad_2[0x66 - 2];
    unsigned char mKind;            // +0x66
    unsigned char _pad_67[0x80 - 0x67];
};

struct ACT_ATR_HEAD {
    unsigned char _pad_0;
    unsigned char mOfs;             // +0x01
    unsigned char _pad_2;
    unsigned char mNum;             // +0x03
};

class classACT_ATR {
public:
    unsigned char _pad_0[0x3c];
    ACT_ATR_HEAD *mpHead;           // +0x3c
    unsigned char _pad_40[0x10];
    ACT_ATR_PARAM mParam[64];       // +0x50
    ACT_ATR_PARAM *data_get(unsigned char id, unsigned char type, unsigned char kind);
};

ACT_ATR_PARAM *classACT_ATR::data_get(unsigned char id, unsigned char type, unsigned char kind)
{
    ACT_ATR_PARAM *pParam;
    int i;

    if (mpHead) {
        pParam = (ACT_ATR_PARAM *)((unsigned char *)mpHead + mpHead->mOfs);
        for (i = mpHead->mNum; i > 0; i--) {
            if (pParam->mId == id && pParam->mType == type) {
                if (kind == 0xff || pParam->mKind == kind) {
                    return pParam;
                }
            }
            pParam++;
        }
    }
    pParam = mParam;
    for (i = 0; i < 64; i++) {
        if (pParam->mId != 0 && pParam->mId == id && pParam->mType == type && pParam->mKind == kind) {
            return pParam;
        }
        pParam++;
    }
    return 0;
}

#endif
