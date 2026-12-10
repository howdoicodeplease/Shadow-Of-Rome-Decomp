// Recovered from emf3.cpp: emf3_target_info_get at 0x3bd400, 328 bytes.
// random step as one expression

#ifndef RECOVERED_EMF3_TARGET_INFO_GET_CPP
#define RECOVERED_EMF3_TARGET_INFO_GET_CPP

extern "C" float sqrtf(float);

#define RAND_STEP() ((*(unsigned int *)0x4ec270) = \
    (((*(unsigned int *)0x4ec270) << 1) + ((*(unsigned int *)0x4ec270) >> 31) + 1) ^ 0x873ca9e5u)

class classPLAYER {
public:
    unsigned char _pad_0[0x90];
    float mPos[4]; // +0x90
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x90];
    float mPos[4]; // +0x90
};

struct EMF3_FREE {
    unsigned char _pad_0[4];
    float mPl_dist; // +0x4
    float mTgt_dist; // +0x8
    unsigned char _pad_c[7];
    unsigned char mTgt_range; // +0x13
    unsigned char _pad_14[5];
    signed char mWait; // +0x19
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x90];
    float mPos[4]; // +0x90
    unsigned char _pad_a0[1140];
    classOBJ_MODEL * mpTarget; // +0x514
    unsigned char _pad_518[1160];
    EMF3_FREE mFree; // +0x9a0
};

extern classPLAYER * DAT_004e6e60;

void emf3_target_info_get(classEMNPC_EX * pEm)
{
    EMF3_FREE * pFree;
    classPLAYER * pPl;

    pPl = DAT_004e6e60;
    pFree = &pEm->mFree;
    if (pFree->mWait == 0) {
    pFree->mPl_dist = sqrtf((pPl->mPos[0] - pEm->mPos[0]) * (pPl->mPos[0] - pEm->mPos[0]) + (pPl->mPos[2] - pEm->mPos[2]) * (pPl->mPos[2] - pEm->mPos[2]));
    if (pEm->mpTarget) {
        pFree->mTgt_dist = sqrtf((pEm->mpTarget->mPos[0] - pEm->mPos[0]) * (pEm->mpTarget->mPos[0] - pEm->mPos[0]) + (pEm->mpTarget->mPos[2] - pEm->mPos[2]) * (pEm->mpTarget->mPos[2] - pEm->mPos[2]));
        if (pFree->mTgt_dist > 700.0f) {
            pFree->mTgt_range = 4;
        } else if (pFree->mTgt_dist > 500.0f) {
            pFree->mTgt_range = 3;
        } else if (pFree->mTgt_dist > 300.0f) {
            pFree->mTgt_range = 2;
        } else {
            pFree->mTgt_range = 1;
        }
    } else {
        pFree->mTgt_range = 0;
    }
    pFree->mWait = RAND_STEP() % 3 + 2;
    } else {
        pFree->mWait--;
    }
}

#endif
