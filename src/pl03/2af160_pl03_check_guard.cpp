// Recovered from pl03.cpp: pl03_check_guard at 0x2af160, 752 bytes.
// big10 clean C

#ifndef RECOVERED_PL03_CHECK_GUARD_CPP
#define RECOVERED_PL03_CHECK_GUARD_CPP

// pl03_check_guard  0x2af160  (752 bytes)
// from pl03.cpp.  Action checks while pl03 guards: attack, a turn to a
// target behind, the two button moves, a step dodge off a fast enemy, then
// the end of the guard (released, or the guard button let go).

class classCHARACTER {
public:
    char pad0[0x248];
    float mSpeed;                   // +0x248
    char pad24c[0x3a4 - 0x24c];
    int *mpMotion_info;             // +0x3a4
};

class classPLAYER {
public:
    char pad0[0x14];
    union {
        unsigned int mRno;
        unsigned char mRno0;
        unsigned char mRno_b[4];    // [2] = mRno2 (+0x16)
    };
    char pad18[8];
    unsigned long mCondition;       // +0x20
    char pad28[0xb2 - 0x28];
    short mRot_y;                   // +0xb2
    char padb4[0x38c - 0xb4];
    classCHARACTER *mpTarget;       // +0x38c
    char pad390[0x514 - 0x390];
    void *mpLock;                   // +0x514
    char pad518[4];
    void *mpWeapon;                 // +0x51c
    char pad520[0x6b0 - 0x520];
    float mTarget_dist;             // +0x6b0
    char pad6b4[0x6bc - 0x6b4];
    short mTarget_dir;              // +0x6bc
    char pad6be[0x7c8 - 0x6be];
    unsigned int mAttr;             // +0x7c8
    char pad7cc[0x7ec - 0x7cc];
    unsigned int mPad_on;           // +0x7ec
    char pad7f0[4];
    unsigned int mPad_trg;          // +0x7f4
};

unsigned int Pl_attack_ck(classPLAYER *, unsigned int);

#define LOCK_BIT 0x20000000000000UL

static inline int ck_button0(classPLAYER *pPl)
{
    if (pPl->mCondition & LOCK_BIT)
        return 0;
    if (pPl->mPad_trg & 0x20000)
        return 1;
    return 0;
}

static inline int ck_button1(classPLAYER *pPl)
{
    if (pPl->mCondition & LOCK_BIT)
        return 0;
    if (pPl->mPad_on & 0x40000)
        return 1;
    return 0;
}

static inline int ck_dodge(classPLAYER *pPl)
{
    classCHARACTER *pTarget = pPl->mpTarget;

    if (pTarget->mpMotion_info[16] >= 4096 && pTarget->mSpeed > 7.0f) {
        if (pPl->mPad_trg & 0x10000)
            return 1;
        if (pPl->mPad_trg & 0x1000000)
            return 2;
    }
    return 0;
}

static inline int ck_lock(classPLAYER *pPl)
{
    if (pPl->mCondition & LOCK_BIT)
        return 0;
    if (pPl->mpLock)
        return 1;
    return 0;
}

static inline int ck_front(classPLAYER *pPl)
{
    if (pPl->mCondition & LOCK_BIT)
        return 0;
    if (pPl->mpLock && pPl->mTarget_dist > 2.0f && (((pPl->mRot_y - pPl->mTarget_dir + 512) & 0xfff) >> 10 & 1))
        return 1;
    return 0;
}

static inline int ck_hold(classPLAYER *pPl)
{
    if (pPl->mCondition & LOCK_BIT)
        return 0;
    if (pPl->mpLock && (pPl->mAttr & 0x1000) && pPl->mpWeapon)
        return 1;
    return 0;
}

unsigned int pl03_check_guard(classPLAYER *pPl)
{
    int flag;

    if (Pl_attack_ck(pPl, 0))
        return 1;
    if (pPl->mRno_b[2] < 3) {
        if (ck_front(pPl)) {
            pPl->mRno = pPl->mRno0 + 0x1c00;
            return 1;
        }
        if (ck_button0(pPl)) {
            pPl->mRno = pPl->mRno0 + 0x100;
            return 1;
        }
        if (ck_button1(pPl)) {
            pPl->mRno = pPl->mRno0 + 0x200;
            return 1;
        }
        if ((flag = ck_dodge(pPl)) != 0) {
            pPl->mRno = (((flag - 1) << 24) + 0x1d00) + pPl->mRno0;
            return 1;
        }
        if (!ck_lock(pPl)) {
            pPl->mRno = pPl->mRno0;
            return 1;
        }
        if (!ck_hold(pPl)) {
            pPl->mRno = pPl->mRno0 + 0x31b00;
            return 1;
        }
    }
    return 0;
}

#endif
