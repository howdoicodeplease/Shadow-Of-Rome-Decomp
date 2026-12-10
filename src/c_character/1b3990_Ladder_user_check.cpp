// Recovered from c_character.cpp: Ladder_user_check at 0x1b3990, 280 bytes.
// big10 clean C

// Recovered from Ladder_user_check at 0x1b3990, 280 bytes.
// Looks through three Work_man character lists for a live character whose
// ladder attribute is pAtr (someone already on that ladder).

#ifndef RECOVERED_LADDER_USER_CHECK_CPP
#define RECOVERED_LADDER_USER_CHECK_CPP

struct ACT_ATR_PARAM;

class classCHARACTER {
public:
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x20 - 1];
    unsigned long mAttr;            // +0x20
    unsigned char _pad_28[0x588 - 0x28];
    ACT_ATR_PARAM *mpLadder_atr;    // +0x588
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST *pNext;           // +0x0
    classCHARACTER *pWork;          // +0x4
};

extern WORK_MAN_LIST *Work_man[];

classCHARACTER *Ladder_user_check(ACT_ATR_PARAM *pAtr)
{
    WORK_MAN_LIST *pList;
    classCHARACTER *pChar;

    for (pList = Work_man[0]; pList; pList = pList->pNext) {
        pChar = pList->pWork;
        if (!(pChar->mFlag & 8) && (pChar->mAttr & 0x20) && pAtr == pChar->mpLadder_atr) {
            return pChar;
        }
    }
    for (pList = Work_man[2]; pList; pList = pList->pNext) {
        pChar = pList->pWork;
        if (!(pChar->mFlag & 8) && (pChar->mAttr & 0x20) && pAtr == pChar->mpLadder_atr) {
            return pChar;
        }
    }
    for (pList = Work_man[1]; pList; pList = pList->pNext) {
        pChar = pList->pWork;
        if (!(pChar->mFlag & 8) && (pChar->mAttr & 0x20) && pAtr == pChar->mpLadder_atr) {
            return pChar;
        }
    }
    return 0;
}

#endif
