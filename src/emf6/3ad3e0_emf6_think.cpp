// Recovered from emf6.cpp: emf6_think at 0x3ad3e0, 2032 bytes.
// fable2 clean C

// Recovered from emf6.cpp: emf6_think at 0x3ad3e0, 2032 bytes.
// emf6 picks its target and next action. While weapons lie on the ground it
// may go for the nearer of the two supply objects it can see; with both
// hands and the back full it fights the player. The action is drawn from a
// table for the distance band and for armed or unarmed.

#ifndef RECOVERED_EMF6_THINK_CPP
#define RECOVERED_EMF6_THINK_CPP

class classWEAPON {
public:
    unsigned char mBe_flag;             // +0x00
    unsigned char _pad_1[0x397 - 1];
    signed char mStatus;                // +0x397
    unsigned char _pad_398[0x4e8 - 0x398];
    unsigned long mWep_attr;            // +0x4e8
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                      // +0x90
    unsigned char _pad_a0[0x382 - 0xa0];
    short mLife;                        // +0x382
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST *pNext;               // +0x00
    void *pWork;                        // +0x04
};

class classWORK_MAN {
public:
    unsigned char _pad_0[0x10];
    WORK_MAN_LIST *mpWeapon_top;        // +0x10
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                      // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mRot_y;                       // +0xb2
    unsigned char _pad_b4[0x514 - 0xb4];
    classOBJ_MODEL *mpTarget;           // +0x514
    unsigned char _pad_518[4];
    classWEAPON *mpWeapon[3];           // +0x51c
    unsigned char _pad_528[0x738 - 0x528];
    unsigned int mEmnpc_rno;            // +0x738
};

struct EMF6_FREE {
    unsigned int mRno_old;              // +0x00
    unsigned char _pad_4[4];
    unsigned char m8;                   // +0x08
    unsigned char mThink_no;            // +0x09
    unsigned char mSupply_flag;         // +0x0a
    unsigned char mb;                   // +0x0b
    unsigned char _pad_c[4];
    float mDist;                        // +0x10
    short mDir;                         // +0x14
    short mDir_diff;                    // +0x16
    float mDist_supply[2];              // +0x18
};

extern EMF6_FREE *DAT_004b1f58 __attribute__((section(".sdata")));
extern classWORK_MAN DAT_004e69e0;
extern unsigned char DAT_00484300[32];
extern unsigned char DAT_00484320[32];
extern unsigned char DAT_00484340[32];
extern unsigned char DAT_00484360[32];
extern unsigned char DAT_00484380[32];
extern unsigned char DAT_004843a0[32];

extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" classOBJ_MODEL *get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" WORK_MAN_LIST *list_search(classWORK_MAN *, unsigned char, unsigned char, unsigned char, WORK_MAN_LIST *);
extern "C" float Vu0_distance(float *, float *);
extern "C" int em_sight_check(classEMNPC_CORE *, float *, int, float *, float, int, int, int, unsigned char);
extern "C" int pos_location_info_calc(classEMNPC_CORE *, float *, float *, short *, short *);

// Weapons lying free (or being dropped) that can be picked up.
static inline int ground_weapon_count(void)
{
    WORK_MAN_LIST *pList;
    classWEAPON *pWep;
    int count;

    count = 0;
    for (pList = DAT_004e69e0.mpWeapon_top; pList; pList = pList->pNext) {
        pWep = (classWEAPON *)pList->pWork;
        if (!(pWep->mBe_flag & 8) && (pWep->mWep_attr & 0x20000000000UL)) {
            switch (pWep->mStatus) {
            case 0:
            case 10:
                count++;
                break;
            }
        }
    }
    return count;
}

void emf6_think(classEMNPC_CORE *pEm)
{
    classOBJ_MODEL *pPl;
    WORK_MAN_LIST *pList;
    classOBJ_MODEL *pTgt;

    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    DAT_004b1f58->mRno_old = pEm->mEmnpc_rno;
    if (!DAT_004b1f58->m8) {
        pEm->mpTarget = pPl;
        DAT_004b1f58->mSupply_flag = 0;
        if (ground_weapon_count()) {
            pList = list_search(&DAT_004e69e0, 2, 49, 0, 0);
            if (pList) {
                pTgt = (classOBJ_MODEL *)pList->pWork;
                if (pTgt->mLife >= 0) {
                    DAT_004b1f58->mDist_supply[0] = Vu0_distance(pEm->mPos, pTgt->mPos);
                    if (em_sight_check(pEm, pEm->mPos, pEm->mRot_y, pTgt->mPos, 800.0f, 4096, 1024, 0, 0)) {
                        pEm->mpTarget = pTgt;
                        DAT_004b1f58->mSupply_flag = 1;
                    }
                }
            }
            pList = list_search(&DAT_004e69e0, 2, 50, 0, 0);
            if (pList) {
                pTgt = (classOBJ_MODEL *)pList->pWork;
                if (pTgt->mLife >= 0) {
                    DAT_004b1f58->mDist_supply[1] = Vu0_distance(pEm->mPos, pTgt->mPos);
                    if (em_sight_check(pEm, pEm->mPos, pEm->mRot_y, pTgt->mPos, 800.0f, 4096, 1024, 0, 0)
                        && DAT_004b1f58->mDist_supply[0] > DAT_004b1f58->mDist_supply[1]) {
                        pEm->mpTarget = pTgt;
                        DAT_004b1f58->mSupply_flag = 1;
                    }
                }
            }
        }
        if (pEm->mpWeapon[0] && pEm->mpWeapon[2]) {
            pEm->mpTarget = pPl;
            DAT_004b1f58->mSupply_flag = 0;
        }
    }
    if (pEm->mpTarget) {
        pos_location_info_calc(pEm, pEm->mpTarget->mPos, &DAT_004b1f58->mDist, &DAT_004b1f58->mDir,
            &DAT_004b1f58->mDir_diff);
    }
    if (DAT_004b1f58->m8) {
        return;
    }
    if (!ground_weapon_count() || (pEm->mpWeapon[0] && pEm->mpWeapon[2])) {
        if (pEm->mpWeapon[2]) {
            if (!DAT_004b1f58->mSupply_flag) {
                if (DAT_004b1f58->mDist < 200.0f) {
                    DAT_004b1f58->mThink_no = 49;
                } else if (DAT_004b1f58->mDist < 400.0f) {
                    DAT_004b1f58->mThink_no = 16;
                } else {
                    DAT_004b1f58->mThink_no = 24;
                }
            }
        } else {
            DAT_004b1f58->mb = 1;
            DAT_004b1f58->mThink_no = 48;
        }
    } else {
        if (!DAT_004b1f58->mSupply_flag) {
            if (DAT_004b1f58->mDist < 200.0f) {
                DAT_004b1f58->mThink_no = 0;
            } else if (DAT_004b1f58->mDist < 400.0f) {
                DAT_004b1f58->mThink_no = 16;
            } else {
                DAT_004b1f58->mThink_no = 24;
            }
        } else if (pEm->mpWeapon[0]) {
            if (DAT_004b1f58->mDist < 200.0f) {
                DAT_004b1f58->mThink_no = DAT_00484300[RAND_STEP() & 0x1f];
            } else if (DAT_004b1f58->mDist < 400.0f) {
                DAT_004b1f58->mThink_no = DAT_00484320[RAND_STEP() & 0x1f];
            } else {
                DAT_004b1f58->mThink_no = DAT_00484340[RAND_STEP() & 0x1f];
            }
        } else {
            if (DAT_004b1f58->mDist < 200.0f) {
                DAT_004b1f58->mThink_no = DAT_00484360[RAND_STEP() & 0x1f];
            } else if (DAT_004b1f58->mDist < 400.0f) {
                DAT_004b1f58->mThink_no = DAT_00484380[RAND_STEP() & 0x1f];
            } else {
                DAT_004b1f58->mThink_no = DAT_004843a0[RAND_STEP() & 0x1f];
            }
        }
    }
    switch (DAT_004b1f58->mThink_no) {
    case 0:
        pEm->mEmnpc_rno = 0;
        break;
    case 16:
        pEm->mEmnpc_rno = 0x200;
        break;
    case 17:
        pEm->mEmnpc_rno = 0x10200;
        break;
    case 18:
        pEm->mEmnpc_rno = 0x20200;
        break;
    case 19:
        pEm->mEmnpc_rno = 0x30200;
        break;
    case 20:
        pEm->mEmnpc_rno = 0x300;
        break;
    case 21:
        pEm->mEmnpc_rno = 0x10300;
        break;
    case 22:
        pEm->mEmnpc_rno = 0x20300;
        break;
    case 23:
        pEm->mEmnpc_rno = 0x30300;
        break;
    case 24:
        pEm->mEmnpc_rno = 0x400;
        break;
    case 32:
        pEm->mEmnpc_rno = 1;
        break;
    case 40:
        pEm->mEmnpc_rno = 0x801;
        break;
    case 41:
        pEm->mEmnpc_rno = 0x901;
        break;
    case 42:
        pEm->mEmnpc_rno = 0xa01;
        break;
    case 43:
        pEm->mEmnpc_rno = 0xb01;
        break;
    case 44:
        pEm->mEmnpc_rno = 0xc01;
        break;
    case 45:
        pEm->mEmnpc_rno = 0xd01;
        break;
    case 48:
        pEm->mEmnpc_rno = 2;
        break;
    case 49:
        pEm->mEmnpc_rno = 0x102;
        break;
    }
}

#endif
