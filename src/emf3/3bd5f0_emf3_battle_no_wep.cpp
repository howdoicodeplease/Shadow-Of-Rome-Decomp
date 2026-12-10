// Recovered from emf3.cpp: emf3_battle_no_wep at 0x3bd5f0, 428 bytes.
// unarmed battle think routine

// Recovered from emf3.cpp: emf3_battle_no_wep at 0x3bd5f0, 428 bytes.
// Unarmed battle think routine: runs the five checks in order and stops at
// the first that takes over.  If none did and the battle is running, it
// goes for a usable weapon lying within 800 units (action 51); otherwise it
// takes the player as its target and runs the near (under 600) or far
// battle step.

#ifndef RECOVERED_EMF3_BATTLE_NO_WEP_CPP
#define RECOVERED_EMF3_BATTLE_NO_WEP_CPP

class classWEAPON;

struct EMF3_FREE {
    classWEAPON *mpWep;         // +0x0
    unsigned char _pad_4[4];
    float mDist;                // +0x8
    unsigned char _pad_c[8];
    unsigned char mAct_flag;    // +0x14
    unsigned char mAct_old;     // +0x15
};

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mId;          // +0x2
    unsigned char _pad_3[0x397 - 3];
    signed char m397;           // +0x397
};

class classEMNPC_CORE {
public:
    classWEAPON *em_useful_weapon_search(float dist, int no);
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x16];
    unsigned char mAct;         // +0x16
    unsigned char mAct_rno;     // +0x17
    unsigned char _pad_18[0x514 - 0x18];
    classEMNPC_CORE *mpTarget;  // +0x514
    unsigned char _pad_518[0x739 - 0x518];
    unsigned char mEmnpc_rno1;  // +0x739
    unsigned char _pad_73a[0x9a0 - 0x73a];
    EMF3_FREE mFree;            // +0x9a0
};

class classWORK_MAN {
public:
    classEMNPC_CORE *set_no_work_get(int type, unsigned int no);
};

extern classWORK_MAN DAT_004e69e0 __attribute__((section(".data")));

unsigned char emf3_battle_mode_ck(classEMNPC_EX *pEm);
unsigned char emf3_patient_ck(classEMNPC_EX *pEm);
unsigned char emf3_damage_ck(classEMNPC_EX *pEm);
unsigned char emf3_guard_ck(classEMNPC_EX *pEm);
unsigned char emf3_pick_up_wep_ck(classEMNPC_EX *pEm);
void emf3_battle_wep00(classEMNPC_EX *pEm);
void emf3_battle_wep01(classEMNPC_EX *pEm);

typedef unsigned char (*EMF3_CK_FUNC)(classEMNPC_EX *);

static inline unsigned char emf3_ck_tbl_exec(EMF3_CK_FUNC *tbl, unsigned char num, classEMNPC_EX *pEm)
{
    unsigned char i;
    for (i = 0; i < num; i++) {
        if (tbl[i](pEm)) {
            return 1;
        }
    }
    return 0;
}

static inline void emf3_act_set(classEMNPC_EX *pEm, unsigned char act)
{
    EMF3_FREE *w = &pEm->mFree;

    if (w->mAct_flag != 1)
        w->mAct_old = act;
    else
        w->mAct_old = pEm->mAct;
    w->mAct_flag = 1;
    pEm->mAct = act;
    pEm->mAct_rno = 0;
    pEm->mEmnpc_rno1 = 0;
}

void emf3_battle_no_wep(classEMNPC_EX *pEm)
{
    void (*emf3_battle_tbl[2])(classEMNPC_EX *) = {
        emf3_battle_wep00, emf3_battle_wep01,
    };
    EMF3_CK_FUNC ck_tbl[5] = {
        emf3_battle_mode_ck, emf3_pick_up_wep_ck, emf3_patient_ck, emf3_damage_ck, emf3_guard_ck,
    };
    classEMNPC_CORE *pEm2;
    classWEAPON *pWep;
    EMF3_FREE *pFree = &pEm->mFree;

    if (emf3_ck_tbl_exec(ck_tbl, 5, pEm)) {
        return;
    }
    if (pEm->mEmnpc_rno1 == 0) {
        return;
    }
    pWep = ((classEMNPC_CORE *)pEm)->em_useful_weapon_search(800.0f, 17);
    if (pWep != 0 && (pWep->mId == 1 || pWep->mId == 0) && pWep->m397 == 0) {
        pFree->mpWep = pWep;
        emf3_act_set(pEm, 51);
        return;
    }
    pEm2 = DAT_004e69e0.set_no_work_get(2, 1);
    if (pEm2 != 0)
        pEm->mpTarget = pEm2;
    if (pFree->mDist < 600.0f)
        emf3_battle_tbl[0](pEm);
    else
        emf3_battle_tbl[1](pEm);
}

#endif
