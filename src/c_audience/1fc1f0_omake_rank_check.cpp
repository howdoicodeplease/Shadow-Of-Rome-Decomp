// Recovered from c_audience.cpp: omake_rank_check at 0x1fc1f0, 328 bytes.
// omake_rank_check

#ifndef RECOVERED_OMAKE_RANK_CHECK_CPP
#define RECOVERED_OMAKE_RANK_CHECK_CPP

// classAUDIENCE::omake_rank_check at 0x1fc1f0 (328 bytes, c_audience.cpp).

struct RANK_VALUE_TBL {
    int mArea;                 // +0x0
    int _pad_4[3];
    int mCopper;               // +0x10
    int mSilver;               // +0x14
    int mGold;                 // +0x18
    int _pad_1c;
    int mType;                 // +0x20
};

class classAUDIENCE {
public:
    unsigned char omake_rank_check(unsigned short area, int value);
};

extern unsigned char DAT_004be304;
extern RANK_VALUE_TBL DAT_00440c80[];
extern RANK_VALUE_TBL DAT_00440da0[];
extern RANK_VALUE_TBL DAT_00440ec0[];
extern RANK_VALUE_TBL DAT_00440fe0[];

unsigned char classAUDIENCE::omake_rank_check(unsigned short area, int value)
{
    RANK_VALUE_TBL * pRvt;
    unsigned char rank;

    rank = 0;
    switch (DAT_004be304) {
    default:
        pRvt = DAT_00440c80;
        break;
    case 1:
        pRvt = DAT_00440da0;
        break;
    case 2:
        pRvt = DAT_00440ec0;
        break;
    case 3:
        pRvt = DAT_00440fe0;
        break;
    }
    for (; pRvt->mArea >= 0; pRvt++) {
        if (pRvt->mArea == area) {
            if (pRvt->mType == 0) {
                if (pRvt->mGold <= value)
                    rank = 4;
                else if (pRvt->mSilver <= value)
                    rank = 3;
                else if (pRvt->mCopper <= value)
                    rank = 2;
            } else {
                if (pRvt->mGold >= value)
                    rank = 4;
                else if (pRvt->mSilver >= value)
                    rank = 3;
                else if (pRvt->mCopper >= value)
                    rank = 2;
            }
            break;
        }
    }
    return rank;
}

#endif
