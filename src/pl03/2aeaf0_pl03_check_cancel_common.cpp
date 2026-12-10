// Recovered from pl03.cpp: pl03_check_cancel_common at 0x2aeaf0, 776 bytes.
// pl03_check_wait inlines reused plus back/7c8 checks

#ifndef RECOVERED_PL03_CHECK_CANCEL_COMMON_CPP
#define RECOVERED_PL03_CHECK_CANCEL_COMMON_CPP

// Recovered from pl03.cpp: pl03_check_cancel_common at 0x2aeaf0, 776 bytes.

class classMOTION_SPLINE {
public:
    unsigned int seq_get(unsigned int work_attr);
    unsigned int attr_get(unsigned int work_attr);
};

class classOBJ_MODEL;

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
    short mRot_y;                   // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x514 - 0x220];
    classOBJ_MODEL *mpTarget;       // +0x514
    unsigned char _pad_518[0x51c - 0x518];
    void *mpWeapon;                 // +0x51c
    unsigned char _pad_520[0x6b0 - 0x520];
    float mTarget_dist;             // +0x6b0
    unsigned char _pad_6b4[0x6bc - 0x6b4];
    short mTarget_dir;              // +0x6bc
    unsigned char _pad_6be[0x6cc - 0x6be];
    unsigned int mAttack_ctrl_flag; // +0x6cc
    unsigned char _pad_6d0[0x7c8 - 0x6d0];
    unsigned int m7c8;              // +0x7c8
    unsigned char _pad_7cc[0x7ec - 0x7cc];
    unsigned int m7ec;              // +0x7ec
    unsigned char _pad_7f0[4];
    unsigned int m7f4;              // +0x7f4
};

unsigned int pl03_equip_exchange_ck(classPLAYER *pPl);
unsigned int Pl_attack_ck(classPLAYER *pPl, unsigned int flag);

#define RNO_SET(p, v) (*(unsigned int *)&(p)->mRno0 = (v) + (p)->mRno0)

static inline int pl03_ck_back(classPLAYER *pPl)
{
    if (pPl->mCondition & 0x20000000000000UL) return 0;
    if (pPl->mpTarget && !(pPl->mTarget_dist <= 2.0f)
        && ((((pPl->mRot_y - pPl->mTarget_dir) + 0x200) & 0xfff) >> 10 & 1)) return 1;
    return 0;
}

static inline int pl03_ck_7c8(classPLAYER *pPl)
{
    if (pPl->mCondition & 0x20000000000000UL) return 0;
    if (pPl->mpTarget && (pPl->m7c8 & 0x1000) && pPl->mpWeapon) return 1;
    return 0;
}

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

unsigned int pl03_check_cancel_common(classPLAYER *pPl)
{
    int flag;

    if ((pPl->mpMotion_spline->seq_get(0) & 0x40000) && Pl_attack_ck(pPl, 0)) {
        return -1;
    }
    if (!(pPl->mpMotion_spline->attr_get(0) & 0x80)) {
        if (!(pPl->mpMotion_spline->seq_get(0) & 0x20000)) return 0;
    } else {
        if (!(pPl->mpMotion_spline->seq_get(0) & 0x10000)) return 0;
    }
    if ((flag = pl03_equip_exchange_ck(pPl))) {
        RNO_SET(pPl, ((flag - 1) << 24) + 0x2900);
        pPl->mAttack_ctrl_flag = 0;
        return 1;
    }
    if (pl03_ck_back(pPl)) {
        RNO_SET(pPl, 0x1c00);
        pPl->mAttack_ctrl_flag = 0;
        return 1;
    }
    if (pl03_ck_7c8(pPl)) {
        RNO_SET(pPl, 0x1b00);
        pPl->mAttack_ctrl_flag = 0;
        return 1;
    }
    if (pl03_ck_target(pPl)) {
        RNO_SET(pPl, 0x1900);
        pPl->mAttack_ctrl_flag = 0;
        return 1;
    }
    if (pl03_ck_7f4(pPl)) {
        RNO_SET(pPl, 0x100);
        pPl->mAttack_ctrl_flag = 0;
        return 1;
    }
    if (pl03_ck_7ec(pPl)) {
        RNO_SET(pPl, 0x200);
        pPl->mAttack_ctrl_flag = 0;
        return 1;
    }
    return 0;
}

#endif
