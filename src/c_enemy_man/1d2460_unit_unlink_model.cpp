// Recovered from c_enemy_man.cpp: unit_unlink_model at 0x1d2460, 624 bytes.
// DeepSeek rewrite (2026-12-09), from 16 words

#ifndef RECOVERED_UNIT_UNLINK_MODEL_CPP
#define RECOVERED_UNIT_UNLINK_MODEL_CPP

// classENEMY_MAN::unit_unlink_model  0x1d2460  (624 bytes)
// from c_enemy_man.cpp.  Detaches a unit from its live model: quits the
// model, saves the model's weapon, status and condition state back into the
// unit, drops the model's slot count, then puts the unit back in the world.

class classWORK_CORE;

struct EM_WEP_FLAG {
    unsigned char f[2];
};

struct EM_WEP_SLOT {
    signed char mId;
    signed char mType;
    unsigned short mLife;
    signed char mHand;
    signed char mSlot;
    EM_WEP_FLAG mFlag;
};

struct EM_WEP_PAIR {
    EM_WEP_SLOT mA;
    EM_WEP_SLOT mB;
};

struct EM_WEP_INFO {
    EM_WEP_SLOT mHand_r;            // +0x0
    EM_WEP_SLOT mHand_l;            // +0x8
    EM_WEP_PAIR mBack;              // +0x10
    signed char mNum;               // +0x20
    signed char mMax;               // +0x21
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition0;      // +0x20
    unsigned long mCondition1;      // +0x28
    unsigned long mCondition2;      // +0x30
    unsigned long mCondition3;      // +0x38
    unsigned char _pad_40[0x342];
    short m382;                     // +0x382
    unsigned char _pad_384[0x22];
    short m3a6;                     // +0x3a6
    unsigned char _pad_3a8[0xa8];
    unsigned char mUnit_no;         // +0x450
    unsigned char _pad_451[0x15f];
    EM_WEP_INFO mWep_info;          // +0x5b0
    unsigned char _pad_5d2[2];
    signed char m5d4;               // +0x5d4
    unsigned char _pad_5d5[0x113];
    unsigned int m6e8;              // +0x6e8
    unsigned char _pad_6ec[0x24];
    int m710;                       // +0x710
    int m714;                       // +0x714
    unsigned char _pad_718[0x48];
    int m760;                       // +0x760
    unsigned char _pad_764[0x18];
    signed char m77c;               // +0x77c
    unsigned char _pad_77d[1];
    unsigned char m77e;             // +0x77e
    unsigned char _pad_77f[0x46];
    signed char m7c5;               // +0x7c5
};

class classEMNPC_CORE : public classCHARACTER {
public:
    void emnpc_quit(void);
};

class classEM_CONTROLLER {
public:
    void ctrl_env_set(int p0, classWORK_CORE *p1);
    void target_protect(void);
};

struct UNIT_LINK {
    unsigned char _pad_0[0x9c];
    int m9c;                        // +0x9c
};

class classEMNPC_UNIT {
public:
    unsigned char _pad_0[0x84];
    unsigned char mUnit_no;         // +0x84
    unsigned char _pad_85[0xb];
    classEM_CONTROLLER mCtrl;       // +0x90
    unsigned char _pad_91[0x63f];
    classEMNPC_CORE *mpEm;          // +0x6d0
    unsigned char _pad_6d4[4];
    UNIT_LINK *mpLink;              // +0x6d8
    unsigned char _pad_6dc[0x584];
    int mc60;                       // +0xc60
    int mc64;                       // +0xc64
    unsigned char _pad_c68[0x20];
    unsigned long mContinue0;       // +0xc88
    unsigned long mContinue1;       // +0xc90
    unsigned char _pad_c98[0x2c];
    EM_WEP_INFO mWep_info;          // +0xcc4
    unsigned char _pad_ce6[3];
    signed char mce9;               // +0xce9
    signed char mcea;               // +0xcea
    unsigned char _pad_ceb[7];
    short mcf2;                     // +0xcf2
    unsigned int mcf4;              // +0xcf4
    int mcf8;                       // +0xcf8
    int local_weapon_info_get(classCHARACTER *ch);
    unsigned long continue_condition_calc(unsigned long mask, int type);
    void into_world(void);
    int blank_adj(void);
};

class classENEMY_MAN {
public:
    unsigned char _pad_0[0x2ec];
    int mUnit_cnt[1];               // +0x2ec
    void unit_cnt_dec(classEMNPC_CORE *pEm, int no);
    void unit_unlink_model(classEMNPC_UNIT *pUnit);
};

static inline void slot_copy(EM_WEP_SLOT *d, EM_WEP_SLOT *s)
{
    d->mId = s->mId;
    d->mType = s->mType;
    d->mLife = s->mLife;
    d->mHand = s->mHand;
    d->mSlot = s->mSlot;
    d->mFlag = s->mFlag;
}

static inline void pair_copy(EM_WEP_PAIR *d, EM_WEP_PAIR *s)
{
    slot_copy(&d->mA, &s->mA);
    slot_copy(&d->mB, &s->mB);
}

static inline void info_copy(EM_WEP_INFO *d, EM_WEP_INFO *s)
{
    EM_WEP_SLOT *pd = &d->mHand_r;
    EM_WEP_SLOT *ps = &s->mHand_r;
    *pd++ = *ps++;
    EM_WEP_SLOT *ps2 = ps++;
    EM_WEP_SLOT *pd2 = pd++;
    *pd2 = *ps2;
    pd[0] = ps[0];
    pd[1] = ps[1];
    d->mNum = s->mNum;
    d->mMax = s->mMax;
}

inline void classENEMY_MAN::unit_cnt_dec(classEMNPC_CORE *pEm, int no)
{
    if (pEm->m7c5) {
        if (mUnit_cnt[no])
            mUnit_cnt[no]--;
        pEm->m7c5 = 0;
    }
}

void classENEMY_MAN::unit_unlink_model(classEMNPC_UNIT *pUnit)
{
    classEMNPC_CORE *pEm;

    pEm = pUnit->mpEm;
    if (pEm) {
        pEm->emnpc_quit();
        pUnit->local_weapon_info_get(pEm);
        info_copy(&pUnit->mWep_info, &pEm->mWep_info);
        pUnit->mContinue0 = pUnit->continue_condition_calc(pEm->mCondition0 | pEm->mCondition1, 0);
        pUnit->mContinue1 = pUnit->continue_condition_calc(pEm->mCondition2 | pEm->mCondition3, 1);
        if (pEm->m382 < 0 && pEm->m77e)
            pUnit->mContinue1 |= 0x1000000000UL;
        pUnit->mce9 = pEm->m77c;
        pUnit->mcea = pEm->m5d4;
        pUnit->mcf4 = pEm->m6e8;
        pUnit->mcf8 = pEm->m760;
        pUnit->mc60 = pEm->m710;
        pUnit->mc64 = pEm->m714;
        pUnit->mUnit_no = pEm->mUnit_no;
        pUnit->mcf2 = pEm->m3a6;
        if (pUnit->mpLink)
            pUnit->mpLink->m9c = 0;
        unit_cnt_dec(pEm, pEm->mUnit_no);
    }
    pUnit->mCtrl.ctrl_env_set(0, (classWORK_CORE *)pUnit);
    pUnit->into_world();
    pUnit->mCtrl.target_protect();
    pUnit->blank_adj();
}

#endif
