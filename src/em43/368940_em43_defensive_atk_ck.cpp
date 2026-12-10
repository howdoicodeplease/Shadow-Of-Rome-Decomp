// Recovered from em43.cpp: em43_defensive_atk_ck at 0x368940, 1368 bytes.
// em43_defensive_atk_ck

#ifndef RECOVERED_EM43_DEFENSIVE_ATK_CK_CPP
#define RECOVERED_EM43_DEFENSIVE_ATK_CK_CPP

// em43_defensive_atk_ck at 0x368940, 1368 bytes.

class classWORK_MAN;

class classCHARACTER {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                 // +0x90
};

class classPLAYER : public classCHARACTER {
};

class classEMNPC_CORE : public classCHARACTER {
};

struct EM43_PARENT {
    unsigned char _pad_0[0x18];
    unsigned char mFree0;          // +0x18
    unsigned char mFree1;          // +0x19
    unsigned char _pad_1a[0x90 - 0x1a];
    float mPos[4];                 // +0x90
};

struct EM43_FREE {
    unsigned char _pad_0[0x10];
    EM43_PARENT *pParent;          // +0x10
    unsigned char _pad_14[0x38 - 0x14];
    short atk_ban_timer;           // +0x38
    unsigned char _pad_3a[0x3e - 0x3a];
    signed char bird_no;           // +0x3e
    unsigned char _pad_3f[0x45 - 0x3f];
    unsigned char action_flag;     // +0x45
    unsigned char old_rno1;        // +0x46
    unsigned char old_rno2;        // +0x47
    unsigned char _pad_48[0x50 - 0x48];
    unsigned char reaction_allow_flag; // +0x50
    unsigned char m51;             // +0x51
    unsigned char _pad_52[0x60 - 0x52];
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST *pNext;
    classEMNPC_CORE *pWork;
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;           // +0x16
    unsigned char _pad_17[0x90 - 0x17];
    float mPos[4];                 // +0x90
    unsigned char _pad_a0[0x514 - 0xa0];
    classCHARACTER *mpTarget;      // +0x514
    unsigned char _pad_518[0x738 - 0x518];
    unsigned char mEmnpc_rno[4];   // +0x738
    unsigned char _pad_73c[0x9a0 - 0x73c];
    signed char mEmnpc_free[96];   // +0x9a0
};

#define FREE(p) ((EM43_FREE *)(p)->mEmnpc_free)
#define POS(p) ((p)->mPos)
#define TGT(p) ((p)->mpTarget)
#define RNO(p, n) ((p)->mEmnpc_rno[n])

extern unsigned int DAT_004ec270;
extern classPLAYER *DAT_004e6e60;
extern char DAT_004e69e0;

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" WORK_MAN_LIST * list_search(classWORK_MAN *, unsigned char, unsigned char, unsigned char, WORK_MAN_LIST *);
extern "C" float sqrtf(float);

inline signed char bird_ck(EM43_PARENT *p, signed char no)
{
    if (p != 0 && no > -1 && (((unsigned char)(p->mFree1 >> no)) & 1))
        return 1;
    return 0;
}

inline void atk_set(classEMNPC_EX *pEm)
{
    EM43_FREE *pFree = FREE(pEm);
    if (FREE(pEm)->old_rno1 != 1)
        pFree->old_rno2 = 5;
    else
        pFree->old_rno2 = pEm->mRno2;
    pFree->old_rno1 = 1;
    pFree->action_flag = 0;
    RNO(pEm, 0) = 5;
    RNO(pEm, 1) = 0;
    RNO(pEm, 2) = 0;
    RNO(pEm, 3) = 0;
}

unsigned char em43_defensive_atk_ck(classEMNPC_EX * pEm)
{
    EM43_PARENT * pParent;
    classEMNPC_CORE * pEm2;
    classPLAYER * pPl;
    EM43_FREE * pFree;
    float dist;
    unsigned int i;
    signed char bird_num;
    unsigned char target_flag;
    WORK_MAN_LIST * pList;

    pFree = FREE(pEm);
    pPl = DAT_004e6e60;
    pEm2 = 0;
    if (pFree->old_rno1 != 1) return 0;
    if (!(pFree->reaction_allow_flag & 2)) return 0;
    pParent = pFree->pParent;
    if (pFree->atk_ban_timer != 0) {
        pFree->atk_ban_timer--;
        return 0;
    }
    if (pFree->m51 == 0) {
        pFree->m51 = RAND_STEP() % 5 + 2;
    } else {
        pFree->m51--;
        return 0;
    }
    if (pParent == 0) {
        dist = sqrtf((TGT(pEm)->mPos[0] - POS(pEm)[0]) * (TGT(pEm)->mPos[0] - POS(pEm)[0]) +
                     (TGT(pEm)->mPos[2] - POS(pEm)[2]) * (TGT(pEm)->mPos[2] - POS(pEm)[2]));
        if (dist < 550.0f) {
            if (pFree->old_rno1 != 1)
                pFree->old_rno2 = 5;
            else
                pFree->old_rno2 = pEm->mRno2;
            pFree->old_rno1 = 1;
            pFree->action_flag = 0;
            RNO(pEm, 0) = 5;
            RNO(pEm, 1) = 0;
            RNO(pEm, 2) = 0;
            RNO(pEm, 3) = 0;
            pFree->atk_ban_timer = RAND_STEP() % 120 + 300;
            return 1;
        }
        pFree->atk_ban_timer = 10;
        return 0;
    }
    if (pFree->pParent != 0 && pFree->bird_no > -1)
        pFree->pParent->mFree0 |= (unsigned char)(1 << pFree->bird_no);
    bird_num = 0;
    for (i = 0; i < 3; i++) {
        if (bird_ck(FREE(pEm)->pParent, (signed char)i))
            bird_num++;
    }
    target_flag = 0;
    switch (bird_num) {
    case 1:
        target_flag = 3;
        break;
    case 2:
        switch (pFree->bird_no) {
        case 0: target_flag = 1; break;
        case 1:
            if (!bird_ck(FREE(pEm)->pParent, 0))
                target_flag = 1;
            else
                target_flag = 2;
            break;
        case 2: target_flag = 2; break;
        default: target_flag = 0; break;
        }
        break;
    case 3:
        switch (pFree->bird_no) {
        case 0: target_flag = 1; break;
        case 1: target_flag = 3; break;
        case 2: target_flag = 2; break;
        }
    }
    if (target_flag & 1) {
        dist = sqrtf((pPl->mPos[0] - pParent->mPos[0]) * (pPl->mPos[0] - pParent->mPos[0]) +
                     (pPl->mPos[2] - pParent->mPos[2]) * (pPl->mPos[2] - pParent->mPos[2]));
        if (dist < 500.0f) {
            TGT(pEm) = pPl;
            atk_set(pEm);
            pFree->atk_ban_timer = RAND_STEP() % 120 + 240;
            return 1;
        }
    }
    if (target_flag & 2) {
        pList = list_search((classWORK_MAN *)&DAT_004e69e0, 2, 243, 0, 0);
        if (pList) pEm2 = pList->pWork;
        if (pEm2) {
            dist = sqrtf((pEm2->mPos[0] - pParent->mPos[0]) * (pEm2->mPos[0] - pParent->mPos[0]) +
                         (pEm2->mPos[2] - pParent->mPos[2]) * (pEm2->mPos[2] - pParent->mPos[2]));
            if (dist < 500.0f) {
                TGT(pEm) = pEm2;
                atk_set(pEm);
                return 1;
            }
        }
    }
    return 0;
}

#endif
