// Recovered from pl03.cpp: pl03_check_lockon at 0x2af450, 840 bytes.
// big10 clean C

// pl03_check_lockon at 0x2af450, 840 bytes.

#ifndef RECOVERED_PL03_CHECK_LOCKON_CPP
#define RECOVERED_PL03_CHECK_LOCKON_CPP

// Player 03 state checks while locked on: attack, lock-on turn, weapon
// action, equip exchange, guard and step inputs, appeal, and leaving the
// lock-on when the target is gone.

class classOBJ_MODEL;

struct PL_CHK_WORK {
    unsigned char _pad_0[0x40];
    int m40;                        // +0x40
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x248];
    float m248;                     // +0x248
    unsigned char _pad_24c[0x3a4 - 0x24c];
    PL_CHK_WORK *m3a4;              // +0x3a4
};

class classPLAYER {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    unsigned char _pad_18[0x20 - 0x18];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0xb2 - 0x28];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x38c - 0xb4];
    classCHARACTER *m38c;           // +0x38c
    unsigned char _pad_390[0x514 - 0x390];
    classOBJ_MODEL *mpTarget;       // +0x514
    unsigned char _pad_518[4];
    void *mpWeapon;                 // +0x51c
    unsigned char _pad_520[0x6b0 - 0x520];
    float m6b0;                     // +0x6b0
    unsigned char _pad_6b4[0x6bc - 0x6b4];
    short m6bc;                     // +0x6bc
    unsigned char _pad_6be[0x7c8 - 0x6be];
    unsigned int m7c8;              // +0x7c8
    unsigned char _pad_7cc[0x7ec - 0x7cc];
    unsigned int m7ec;              // +0x7ec
    unsigned char _pad_7f0[4];
    unsigned int m7f4;              // +0x7f4
};

unsigned int pl03_equip_exchange_ck(classPLAYER *pPl);
int Pl_attack_ck(classPLAYER *pPl, unsigned int);

#define RNO_SET(p, v) (*(unsigned int *)&(p)->mRno0 = (v) + (p)->mRno0)

static inline int pl03_ck_target(classPLAYER *pPl)
{
    if (pPl->mCondition & 0x20000000000000UL) return 0;
    if (pPl->mpTarget) return 1;
    return 0;
}

static inline int pl03_ck_7f4(classPLAYER *pPl)
{
    if (pPl->mCondition & 0x20000000000000UL) return 0;
    if (pPl->m7f4 & 0x20000) return 1;
    return 0;
}

static inline int pl03_ck_7ec(classPLAYER *pPl)
{
    if (pPl->mCondition & 0x20000000000000UL) return 0;
    if (pPl->m7ec & 0x40000) return 1;
    return 0;
}

static inline int pl03_ck_appeal(classPLAYER *pPl)
{
    if (pPl->m38c->m3a4->m40 >= 4096 && pPl->m38c->m248 > 7.0f) {
        if (pPl->m7f4 & 0x10000) return 1;
        if (pPl->m7f4 & 0x1000000) return 2;
    }
    return 0;
}

static inline int pl03_ck_lock_turn(classPLAYER *pPl)
{
    if (pPl->mCondition & 0x20000000000000UL) return 0;
    if (pPl->mpTarget && pPl->m6b0 > 2.0f && ((pPl->mDir_y - pPl->m6bc + 512) & 0xfff) >> 10 & 1) return 1;
    return 0;
}

static inline int pl03_ck_7c8(classPLAYER *pPl)
{
    if (pPl->mCondition & 0x20000000000000UL) return 0;
    if (pPl->mpTarget && (pPl->m7c8 & 0x1000) && pPl->mpWeapon) return 1;
    return 0;
}

unsigned int pl03_check_lockon(classPLAYER *pPl)
{
    int no;

    if (pPl->mRno2 > 1) {
        if (Pl_attack_ck(pPl, 0)) {
            return 1;
        }
        if (pl03_ck_lock_turn(pPl)) {
            RNO_SET(pPl, 0x1c00);
            return 1;
        }
        if (pl03_ck_7c8(pPl)) {
            RNO_SET(pPl, 0x1b00);
            return 1;
        }
    }
    if (pPl->mRno2 > 0) {
        if ((no = pl03_equip_exchange_ck(pPl))) {
            RNO_SET(pPl, ((no - 1) << 24) + 0x2900);
            return 1;
        }
        if (pl03_ck_7f4(pPl)) {
            RNO_SET(pPl, 0x100);
            return 1;
        }
        if (pl03_ck_7ec(pPl)) {
            RNO_SET(pPl, 0x200);
            return 1;
        }
    }
    if ((no = pl03_ck_appeal(pPl))) {
        RNO_SET(pPl, ((no - 1) << 24) + 0x1d00);
        return 1;
    }
    if (!pl03_ck_target(pPl)) {
        RNO_SET(pPl, 0);
        return 1;
    }
    return 0;
}

#endif
