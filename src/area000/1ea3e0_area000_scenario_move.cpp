// Recovered from area000.cpp: area000_scenario_move at 0x1ea3e0, 352 bytes.
// big10 clean C

// Recovered from area000.cpp: area000_scenario_move at 0x1ea3e0.
// Step 0 waits for a group-2 character to appear; step 1 waits until every
// live group-2 character carries condition bit 36, then adds the frame time
// to the area clock and requests the next area (layout depends on whether
// the step time is under 4). Returns 0 while waiting.

#ifndef RECOVERED_AREA000_SCENARIO_MOVE_CPP
#define RECOVERED_AREA000_SCENARIO_MOVE_CPP

class classEMNPC_CORE {
public:
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x2f];
    unsigned long mCondition;       // +0x30
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST *next;            // +0x0
    classEMNPC_CORE *pChar;         // +0x4
};

class classWORK_MAN {
public:
    WORK_MAN_LIST *mpList[16];
};

class classAREA {
public:
    unsigned char mRno;             // +0x0
    unsigned char _pad_1[0x9c - 1];
    unsigned int m9c;               // +0x9c
};

struct AREA_REQ {
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
};

extern classAREA Area;
extern classWORK_MAN DAT_004e69e0;
extern unsigned int DAT_004e7cf0;
extern int DAT_0055265c;
extern AREA_REQ DAT_004be2f8;

int area000_scenario_move(classAREA *pArea)
{
    WORK_MAN_LIST *pList;
    classEMNPC_CORE *pEm;
    int ret;

    pList = DAT_004e69e0.mpList[2];
    ret = 1;
    switch (pArea->mRno) {
    case 0:
        ret = 0;
        for (; pList; pList = pList->next) {
            if (pList->pChar->mFlag) {
                pArea->mRno = 1;
            }
        }
        break;
    case 1:
        for (; pList; pList = pList->next) {
            pEm = pList->pChar;
            if (pEm->mFlag && !(pEm->mCondition & ((unsigned long)16 << 32))) {
                ret = 0;
                break;
            }
        }
        if (ret) {
            pArea->mRno++;
            DAT_0055265c += DAT_004e7cf0;
            if (DAT_004e7cf0 > 3) {
                Area.m9c |= 0x800;
                DAT_004be2f8.m0 = 2;
                DAT_004be2f8.m1 = 1;
                DAT_004be2f8.m2 = 2;
            } else {
                Area.m9c |= 0x800;
                DAT_004be2f8.m0 = 2;
                DAT_004be2f8.m1 = 2;
                DAT_004be2f8.m2 = 1;
            }
        }
        break;
    case 2:
        break;
    }
    return ret;
}

#endif
