// Recovered from pl_common.cpp: Pl_check_throw at 0x1669d0, 1112 bytes.
// group3 clean C

#ifndef RECOVERED_PL_CHECK_THROW_CPP
#define RECOVERED_PL_CHECK_THROW_CPP

class classWEAPON {
public:
    char pad0[0x4e8];
    unsigned long mWep_attr;
};

class classPLAYER {
public:
    char pad0[2];
    unsigned char mId;
    char pad3[0x14 - 3];
    unsigned char mRno0;
    char pad15[0x448 - 0x15];
    unsigned long mDamage_flag;     // +0x448
    char pad450[0x4cc - 0x450];
    signed char m4cc;               // +0x4cc
    char pad4cd[0x520 - 0x4cd];
    classWEAPON *mpWeapon_l;        // +0x520
    char pad524[0x5d8 - 0x524];
    unsigned char m5d8;             // +0x5d8
    char pad5d9[0x624 - 0x5d9];
    signed char m624;               // +0x624
    char pad625[0x6cc - 0x625];
    unsigned int mAttack_ctrl_flag; // +0x6cc
    short m6d0;                     // +0x6d0
    char pad6d2[0x7ec - 0x6d2];
    unsigned int m7ec;              // +0x7ec
};

extern unsigned int DAT_005233a4;
extern unsigned char DAT_005233b2;
extern unsigned int DAT_00552230;

unsigned int Pl00_attack_ck(classPLAYER *, unsigned int);
unsigned int Pl03_attack_ck(classPLAYER *, unsigned int);
unsigned int Pl10_attack_ck(classPLAYER *, unsigned int);
void Pl_wait_param_set(classPLAYER *, int);
int Pl_check_cancel_common(classPLAYER *, int);

#define RNO_SET(p, v) (*(unsigned int *)&(p)->mRno0 = (v) + (p)->mRno0)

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

static inline int pl_drag_ck(classPLAYER *pPl)
{
    if (!(DAT_00552230 & 0x20000)) return 0;
    if (pPl->m5d8 != 0) return 0;
    if (pPl->m7ec & 0x100000) return 1;
    return 0;
}

static inline int pl_throw_type(classPLAYER *pPl)
{
    classWEAPON *pWep = pPl->mpWeapon_l;
    if (pPl->m7ec & 0x10000) {
        if (!(pPl->mDamage_flag & 0xc0)) return 1;
        if (!(pPl->m7ec & 0x400000) || (pWep && (pWep->mWep_attr & 0x800000000000UL))) return 1;
        return 2;
    }
    return 0;
}

unsigned int Pl_check_throw(classPLAYER *pPl)
{
    int ret;

    if (pPl->mAttack_ctrl_flag == 0) {
        if (pPl->m6d0 == 0 && (!(DAT_005233a4 & 4) || !(DAT_005233b2 & 1))) {
            if (Pl_attack_ck(pPl, 4)) return 1;
        }
        if (!pl_drag_ck(pPl)) {
            if (pl_throw_type(pPl) && pPl->m4cc == 3)
                RNO_SET(pPl, 0x1900);
            else
                Pl_wait_param_set(pPl, 0);
            return 1;
        }
    }
    else if (!(pPl->mDamage_flag & 0xc0)) {
        if (pPl->m624 == 0) return 0;
        if (Pl_attack_ck(pPl, 6)) return 1;
    }
    if (!pl_drag_ck(pPl)) {
        ret = Pl_check_cancel_common(pPl, 0);
        if (ret) {
            if (ret > 0) Pl_wait_param_set(pPl, 0);
            return 1;
        }
    }
    return 0;
}

#endif
