// Recovered from c_area.cpp: get_pl_start_pos at 0x1e6b30, 240 bytes.
// group1 clean C

#ifndef RECOVERED_GET_PL_START_POS_CPP
#define RECOVERED_GET_PL_START_POS_CPP

// Recovered from c_area.cpp: classAREA::get_pl_start_pos at 0x1e6b30, 240 bytes.
// Player start position: the pending override position if one is set
// (consumed here), else the position of the entry door of this type.

struct PL_START_POS {
    float mPos[3];                 // +0x00
    short mRot;                    // +0x0c
    short mRot2;                   // +0x0e
};

struct ACT_ATR_PARAM {
    unsigned char _pad_0[0xa];
    short m0a;                     // +0x0a
    short m0c;                     // +0x0c
    unsigned char _pad_e[0x20 - 0xe];
    float mPos[3];                 // +0x20
};

class classACT_ATR {
public:
    ACT_ATR_PARAM *door_search(unsigned char);
};

extern classACT_ATR DAT_004e8080;
extern unsigned char DAT_00552657;
extern short DAT_00552688;
extern short DAT_0055268a;
extern short DAT_0055268c;
extern unsigned short DAT_0055268e;

class classAREA {
public:
    ACT_ATR_PARAM *get_pl_start_pos(PL_START_POS *pStt_pos, unsigned char type);
};

ACT_ATR_PARAM *classAREA::get_pl_start_pos(PL_START_POS *pStt_pos, unsigned char type)
{
    ACT_ATR_PARAM *pAtr;

    if (DAT_00552657 == 0) {
        pAtr = DAT_004e8080.door_search(type);
        if (pAtr != 0) {
            pStt_pos->mPos[0] = pAtr->mPos[0];
            pStt_pos->mPos[1] = pAtr->mPos[1];
            pStt_pos->mPos[2] = pAtr->mPos[2];
            pStt_pos->mRot = pAtr->m0a;
            pStt_pos->mRot2 = pAtr->m0c;
        } else {
            pStt_pos->mPos[0] = 0.0f;
            pStt_pos->mPos[1] = 0.0f;
            pAtr = 0;
            pStt_pos->mPos[2] = 0.0f;
            pStt_pos->mRot = 0;
            pStt_pos->mRot2 = 0;
        }
    } else {
        pAtr = 0;
        pStt_pos->mPos[0] = DAT_00552688;
        pStt_pos->mPos[1] = DAT_0055268a;
        pStt_pos->mPos[2] = DAT_0055268c;
        pStt_pos->mRot = DAT_0055268e;
        pStt_pos->mRot2 = DAT_0055268e;
        DAT_00552657 = 0;
    }
    return pAtr;
}

#endif
