// Recovered from c_light.cpp: set_data at 0x226700, 636 bytes.
// group3 clean C

#ifndef RECOVERED_SET_DATA_CPP
#define RECOVERED_SET_DATA_CPP

struct LIGHT_ENTRY {
    unsigned char mType : 3;
    unsigned char mGroup : 5;
    unsigned char mFlag;
};

struct LIGHT_LIST {
    unsigned int mNum;
    LIGHT_ENTRY *mpEntry[1];
};

struct LIGHT_GRID {
    char pad0[0x10];
    int mW;
    int mH;
    LIGHT_LIST *mpCell[1];
};

struct LIGHT_TBL {
    unsigned short mNum;
    unsigned short pad;
    unsigned char *mpData[1];
};

struct LIGHT_HEAD {
    int mMagic;
    unsigned short mVer;
    unsigned short pad6;
    LIGHT_GRID *mpGrid;
    LIGHT_TBL *mpTbl;
    unsigned char *mp10;
    LIGHT_LIST mList;
};

class classLIGHT {
public:
    char pad0[0xc84];
    LIGHT_HEAD *mpData;
    int mNum;
    LIGHT_ENTRY *mpList[32];
    void set_data(unsigned char *pBuf);
};

extern char DAT_0049f200[];
extern char DAT_0049f230[];
extern "C" int printf(const char *, ...);

void classLIGHT::set_data(unsigned char *pBuf)
{
    LIGHT_HEAD *pHead = (LIGHT_HEAD *)pBuf;

    if (pHead->mMagic != 0x54494c) {
        printf(DAT_0049f200);
        return;
    }
    if (pHead->mVer != 9 && pHead->mVer != 10) {
        printf(DAT_0049f230);
        return;
    }
    mpData = pHead;
    mpData->mpGrid = (LIGHT_GRID *)(pBuf + (int)mpData->mpGrid);
    mpData->mpTbl = (LIGHT_TBL *)(pBuf + (int)mpData->mpTbl);
    mpData->mp10 = pBuf + (int)mpData->mp10;
    {
        LIGHT_LIST *pL = &mpData->mList;
        unsigned int i;
        for (i = 0; i < pL->mNum; i++)
            pL->mpEntry[i] = (LIGHT_ENTRY *)(pBuf + (int)pL->mpEntry[i]);
    }
    if (pHead->mVer == 9) {
        LIGHT_LIST *pL = &mpData->mList;
        unsigned int i;
        for (i = 0; i < pL->mNum; i++)
            pL->mpEntry[i]->mGroup = 0x1f;
    }
    {
        LIGHT_GRID *pGrid = mpData->mpGrid;
        unsigned int n = pGrid->mW * pGrid->mH;
        unsigned int i;
        for (i = 0; i < n; i++) {
            pGrid->mpCell[i] = (LIGHT_LIST *)(pBuf + (int)pGrid->mpCell[i]);
            {
                LIGHT_LIST *pL = pGrid->mpCell[i];
                unsigned int j;
                for (j = 0; j < pL->mNum; j++)
                    pL->mpEntry[j] = (LIGHT_ENTRY *)(pBuf + (int)pL->mpEntry[j]);
            }
        }
    }
    {
        LIGHT_TBL *pT = mpData->mpTbl;
        unsigned int i;
        for (i = 0; i < pT->mNum; i++)
            pT->mpData[i] = pBuf + (int)pT->mpData[i];
    }
    mNum = 0;
    {
        LIGHT_LIST *pL = &mpData->mList;
        unsigned int i;
        for (i = 0; i < pL->mNum; i++) {
            LIGHT_ENTRY *pE = pL->mpEntry[i];
            unsigned char flag = pL->mpEntry[i]->mFlag;
            if (!(flag & 1)) {
                if (flag & 0x40)
                    mpList[mNum++] = pE;
                if (mNum == 32)
                    return;
            }
        }
    }
}

#endif
