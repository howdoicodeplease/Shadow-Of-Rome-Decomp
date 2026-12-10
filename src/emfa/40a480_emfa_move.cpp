// Recovered from emfa.cpp: emfa_move at 0x40a480, 428 bytes.
// small clean C

#ifndef RECOVERED_EMFA_MOVE_CPP
#define RECOVERED_EMFA_MOVE_CPP

struct EMFA_FREE {
    unsigned char _pad_0[8];
    float mTarget_dist;      // +0x08
    short mTarget_ang;       // +0x0c
    short mTarget_dir;       // +0x0e
    unsigned char _pad_10[4];
    short mTimer;            // +0x14
    unsigned char _pad_16[2];
    unsigned char mThink_no; // +0x18
    unsigned char _pad_19[0x22 - 0x19];
    unsigned char mLife_rank; // +0x22
};

struct CHARA_POS {
    unsigned char _pad_0[0x90];
    float mPos[4];
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x28];
    unsigned long mCondition; // +0x28
    unsigned char _pad_30[0x380 - 0x30];
    short mLife;             // +0x380
    short mLife_now;         // +0x382
    unsigned char _pad_384[0x514 - 0x384];
    CHARA_POS *mpTarget;     // +0x514
    unsigned char _pad_518[0x738 - 0x518];
    unsigned char mRno2;     // +0x738
    unsigned char _pad_739[0x9a0 - 0x739];
    EMFA_FREE mFree;         // +0x9a0
    int pos_location_info_calc(float *pos, float *dist, short *ang, short *dir);
};

void emfa_init(classEMNPC_EX *pEm);
void emfa_battle(classEMNPC_EX *pEm);
void emfa_move0_normal(classEMNPC_EX *pEm);
void emfa_move0_attack(classEMNPC_EX *pEm);
void emfa_move0_special(classEMNPC_EX *pEm);
extern "C" void emfa_wepdd_ck(classEMNPC_EX *);

static inline void emfa_life_rank_set(classEMNPC_EX *pEm)
{
    EMFA_FREE *pFree;
    int i;
    short *pLife_max;
    short *pLife;

    i = pEm->mFree.mLife_rank;
    if (i < 5) {
        pFree = &pEm->mFree;
        pLife_max = &pEm->mLife;
        pLife = &pEm->mLife_now;
        do {
        if (*pLife > (4 - i) * *pLife_max / 5) {
            pFree->mLife_rank = i;
            i = 5;
        }
            i++;
        } while (i < 5);
    }
}

void emfa_move(classEMNPC_EX *pEm)
{
    void (*emfa_think_tbl[2])(classEMNPC_EX *) = {
        emfa_init, emfa_battle,
    };
    void (*emfa_move_tbl[3])(classEMNPC_EX *) = {
        emfa_move0_normal, emfa_move0_attack, emfa_move0_special,
    };
    EMFA_FREE *pFree;
    unsigned char no;
    short dec;

    pFree = &pEm->mFree;
    if (pEm->mpTarget) {
        pEm->pos_location_info_calc(pEm->mpTarget->mPos, &pFree->mTarget_dist,
                                    &pFree->mTarget_ang, &pFree->mTarget_dir);
    }
    if (!(pEm->mCondition & 0x40000000)) {
        dec = 1;
    } else {
        dec = 0;
    }
    if (pFree->mTimer > dec) {
        pFree->mTimer -= dec;
    } else {
        pFree->mTimer = 0;
    }
    emfa_wepdd_ck(pEm);
    emfa_think_tbl[pFree->mThink_no](pEm);
    if (pEm->mRno2 < 15) {
        no = 0;
    } else if (pEm->mRno2 < 40) {
        no = 1;
    } else {
        no = 2;
    }
    emfa_move_tbl[no](pEm);
    emfa_life_rank_set(pEm);
}

#endif
