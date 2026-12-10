// Recovered from em42.cpp: em42_search_rock at 0x38ec40, 284 bytes.
// em42_search_rock matched (group2)

#ifndef RECOVERED_EM42_SEARCH_ROCK_CPP
#define RECOVERED_EM42_SEARCH_ROCK_CPP

// em42_search_rock at 0x38ec40 (em42.cpp).

class classWEAPON {
public:
    unsigned char mFlag;           // +0x0
    unsigned char _pad_1;
    unsigned char mId;             // +0x2
    unsigned char _pad_3[0x90 - 3];
    float mPos[4];                 // +0x90
    unsigned char _pad_a0[0x397 - 0xa0];
    signed char m397;              // +0x397
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                 // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir;                    // +0xb2
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST * pNext;         // +0x0
    classWEAPON * pWork;           // +0x4
};

struct EM42_WORK {
    unsigned char _pad_0[0x2c];
    short mTimer;                  // +0x2c
    unsigned char _pad_2e[2];
    classWEAPON * mpRock;          // +0x30
};

extern WORK_MAN_LIST * DAT_004e69f0;
extern EM42_WORK * DAT_004b1f0c __attribute__((section(".sdata")));

extern "C" float Vu0_distance(float *, float *);
extern "C" short Dir_get(float, float, float, float);
extern "C" int Dir_ck(short, short, short);

int em42_search_rock(classEMNPC_CORE * pEm)
{
    WORK_MAN_LIST * pList;
    classWEAPON * pWep;
    float dist;
    short dir;

    for (pList = DAT_004e69f0; pList; pList = pList->pNext) {
        pWep = pList->pWork;
        if (!(pWep->mFlag & 8) && pWep->mId == 35 && !pWep->m397) {
            dist = Vu0_distance(pEm->mPos, pWep->mPos);
            dir = Dir_get(pEm->mPos[0], pEm->mPos[2], pWep->mPos[0], pWep->mPos[2]);
            if (dist > 500.0f && dist < 600.0f && !(short)Dir_ck(pEm->mDir, dir, 640)) {
                DAT_004b1f0c->mpRock = pWep;
                DAT_004b1f0c->mTimer = 300;
                return 1;
            }
        }
    }
    return 0;
}

#endif
