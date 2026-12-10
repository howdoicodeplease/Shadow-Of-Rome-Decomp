// Recovered from pl_common.cpp: Pl_check_walk at 0x16ac70, 1960 bytes.
// big10 clean C

#ifndef RECOVERED_PL_CHECK_WALK_CPP
#define RECOVERED_PL_CHECK_WALK_CPP

class classWEAPON {
public:
    char pad0[0x4e8];
    unsigned long mWep_equip_flag;
};

class classPLAYER {
public:
    char pad0[2];
    unsigned char mId;
    char pad3[0x14 - 3];
    unsigned char mRno0;
    char pad15[0x20 - 0x15];
    unsigned long mCondition;       // +0x20
    char pad28[0xb2 - 0x28];
    short mDir;                     // +0xb2
    char padb4[0x448 - 0xb4];
    unsigned long mAttribute;       // +0x448
    char pad450[0x4ca - 0x450];
    signed char m4ca;               // +0x4ca
    char pad4cb;
    signed char m4cc;               // +0x4cc
    char pad4cd[0x51c - 0x4cd];
    classWEAPON *mpWeapon[2];       // +0x51c
    char pad524[0x5d8 - 0x524];
    unsigned char m5d8;             // +0x5d8
    char pad5d9[0x690 - 0x5d9];
    unsigned int mRno_next;         // +0x690
    char pad694[0x6b0 - 0x694];
    float mStick_len;               // +0x6b0
    char pad6b4[0x6bc - 0x6b4];
    short mStick_dir;               // +0x6bc
    char pad6be[0x6d0 - 0x6be];
    short m6d0;                     // +0x6d0
    char pad6d2[0x7ec - 0x6d2];
    unsigned int mPad_on;           // +0x7ec
    char pad7f0[0x7f4 - 0x7f0];
    unsigned int m7f4;              // +0x7f4
};

extern unsigned int DAT_00552230;
extern unsigned char DAT_0055140d;
extern short DAT_00523302;

unsigned int Pl00_attack_ck(classPLAYER *, unsigned int);
unsigned int Pl03_attack_ck(classPLAYER *, unsigned int);
unsigned int Pl10_attack_ck(classPLAYER *, unsigned int);
unsigned char Check_Round_Item_Num();
unsigned int Pl_hide_shift_ck(classPLAYER *, unsigned int);
unsigned int Pl_walk_ck(classPLAYER *);
unsigned int Pl_run_ck(classPLAYER *);

#define RNO_SET(p, v) (*(unsigned int *)&(p)->mRno0 = (v) + (p)->mRno0)
#define RNO_NEXT_SET(p, v) ((p)->mRno_next = (v) + (p)->mRno0)
static inline unsigned char pl_rno_stack_ck(classPLAYER *pPl)
{
    int ret = pPl->m4cc >= 2;
    return ret;
}

#define ABS(x) ((x) < 0 ? -(x) : (x))

static inline unsigned int Pl_attack_ck(classPLAYER *pPl, unsigned int type)
{
    unsigned int ret;
    switch (pPl->mId) {
    case 0:
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
        ret = Pl00_attack_ck(pPl, type);
        break;
    case 3:
    case 10:
        ret = Pl03_attack_ck(pPl, type);
        break;
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
        ret = Pl10_attack_ck(pPl, type);
        break;
    default:
        ret = 0;
        break;
    }
    return ret;
}

static inline unsigned int Pl_search_ck(classPLAYER *pPl)
{
    pPl->mCondition |= 0x8000000000000UL;
    if ((pPl->m7f4 & 0x200000) && Check_Round_Item_Num())
        return 1;
    return 0;
}

static inline unsigned int Pl_throw_ck(classPLAYER *pPl)
{
    if (!(DAT_00552230 & 0x20000)) return 0;
    if (pPl->m5d8 != 0) return 0;
    if (pPl->mPad_on & 0x100000) return 1;
    return 0;
}

static inline unsigned int Pl_guard_ck(classPLAYER *pPl)
{
    classWEAPON *pWep_rh = pPl->mpWeapon[0];
    classWEAPON *pWep_lh = pPl->mpWeapon[1];
    if (pPl->mAttribute & 0xc0)
        return 0;
    if ((pPl->mPad_on & 0x1000000) == 0)
        goto ret0;
    if (pWep_rh == 0)
        goto ret1;
    if (pWep_rh->mWep_equip_flag & 0x400000000UL)
        goto ret1;
    if (pWep_lh == 0)
        goto ret0;
    if ((pWep_lh->mWep_equip_flag & 0x20000000UL) == 0)
        goto ret0;
ret1:
    return 1;
ret0:
    return 0;
}

static inline unsigned int Pl_stepwalk_ck(classPLAYER *pPl)
{
    classWEAPON *pWep_lh = pPl->mpWeapon[1];
    if ((pPl->mPad_on & 0x10000) == 0)
        goto ret0;
    if (pPl->mStick_len <= 2.0f)
        goto ret0;
    if ((pPl->mAttribute & 0xc0) == 0)
        return 1;
    if ((pPl->mPad_on & 0x400000) == 0)
        goto ret1;
    if (pWep_lh == 0)
        goto ret2;
    if ((pWep_lh->mWep_equip_flag & 0x800000000000UL) == 0)
        goto ret2;
ret1:
    return 1;
ret2:
    return 2;
ret0:
    return 0;
}

static inline unsigned int Pl_lockon_ck(classPLAYER *pPl)
{
    classWEAPON *pWep_lh = pPl->mpWeapon[1];
    if ((pPl->mPad_on & 0x10000) == 0)
        goto ret0;
    if ((pPl->mAttribute & 0xc0) == 0)
        return 1;
    if ((pPl->mPad_on & 0x400000) == 0)
        goto ret1;
    if (pWep_lh == 0)
        goto ret2;
    if ((pWep_lh->mWep_equip_flag & 0x800000000000UL) == 0)
        goto ret2;
ret1:
    return 1;
ret2:
    return 2;
ret0:
    return 0;
}

static inline short Pl_hold_ck(classPLAYER *pPl)
{
    if (pPl->mAttribute & 0xc0) {
        if (!(DAT_00552230 & 0x40000)) return 0;
    }
    else if (!(DAT_00552230 & 0x10000)) return 0;
    int v = pPl->m6d0;
    if (v != 0) return v;
    if (pPl->mPad_on & 0x800000) return 1;
    return 0;
}

static inline unsigned int Pl_step_ck(classPLAYER *pPl)
{
    if (pPl->m5d8 == 0) return 0;
    if (!(pPl->mPad_on & 0x10000) && pPl->mStick_len > 2.0f) {
        if (((pPl->mDir - 0x400) & 0xfff) < 0x300) return 1;
        if (((pPl->mDir - pPl->mStick_dir - 0x900) & 0xfff) < 0x300) return 2;
    }
    return 0;
}

static inline unsigned int Pl_quickturn_ck(classPLAYER *pPl)
{
    if ((DAT_0055140d >> 2) == 3) return 0;
    if (ABS(DAT_00523302) > 256) return 0;
    if (pPl->m5d8) return 0;
    if (!(pPl->mPad_on & 0x10000) && pPl->mStick_len > 2.0f && !pPl->m4ca
        && ((pPl->mDir - pPl->mStick_dir - 1792) & 0xfff) < 512)
        return 1;
    return 0;
}

unsigned int Pl_check_walk(classPLAYER *pPl)
{
    unsigned int ret;

    if (Pl_attack_ck(pPl, 0)) return 1;
    if (Pl_search_ck(pPl)) {
        RNO_SET(pPl, 0x2100);
        return 1;
    }
    if (Pl_throw_ck(pPl)) {
        if (!pl_rno_stack_ck(pPl)) {
            RNO_SET(pPl, 0x2b00);
        }
        else {
            RNO_SET(pPl, 0x4002700);
            RNO_NEXT_SET(pPl, 0x2b00);
        }
        return 1;
    }
    if (Pl_guard_ck(pPl)) {
        RNO_SET(pPl, 0x1b00);
        return 1;
    }
    if ((ret = Pl_stepwalk_ck(pPl)) != 0) {
        if (ret == 1)
            RNO_SET(pPl, 0x1d00);
        else
            RNO_SET(pPl, 0x1e00);
        return 1;
    }
    if ((ret = Pl_lockon_ck(pPl)) != 0) {
        if (ret == 1) {
            if (!pl_rno_stack_ck(pPl)) {
                RNO_SET(pPl, 0x1900);
            }
            else {
                RNO_SET(pPl, 0x4002700);
                RNO_NEXT_SET(pPl, 0x1900);
            }
        }
        else if (!pl_rno_stack_ck(pPl)) {
            RNO_SET(pPl, 0x1a00);
        }
        else {
            RNO_SET(pPl, 0x4002700);
            RNO_NEXT_SET(pPl, 0x1a00);
        }
        return 1;
    }
    if (Pl_hold_ck(pPl)) {
        RNO_SET(pPl, 0x500);
        return 1;
    }
    if ((ret = Pl_hide_shift_ck(pPl, 0)) != 0) {
        if (ret == 1)
            RNO_SET(pPl, 0xf00);
        else
            RNO_SET(pPl, 0x1000c00);
        return 1;
    }
    if ((ret = Pl_step_ck(pPl)) != 0) {
        RNO_SET(pPl, ((ret - 1) << 24) + 0x1f00);
        return 1;
    }
    if (Pl_quickturn_ck(pPl)) {
        RNO_SET(pPl, 0x2000);
        return 1;
    }
    if (!Pl_walk_ck(pPl)) {
        RNO_SET(pPl, 0);
        return 1;
    }
    if ((ret = Pl_run_ck(pPl)) != 0) {
        RNO_SET(pPl, ((ret - 1) << 24) + 0x1700);
        return 1;
    }
    return 0;
}

#endif
