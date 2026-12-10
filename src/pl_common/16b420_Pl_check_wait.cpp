// Recovered from pl_common.cpp: Pl_check_wait at 0x16b420, 2008 bytes.
// fable2 clean C

// Recovered from pl_common.cpp: Pl_check_wait at 0x16b420, 2008 bytes.
// Every way out of the standing wait, in priority order: forced wait change,
// attack, search, throw, guard, step walk, lock-on, crouch, hiding against a
// wall, first-person turn, quick turn, walk, run.

#ifndef RECOVERED_PL_CHECK_WAIT_CPP
#define RECOVERED_PL_CHECK_WAIT_CPP

class classCHARACTER {
public:
    char pad0[0x4e8];
    unsigned long m4e8;
};
struct PL_MOVE_INPUT {
    float Pos[4];
    float Spd;
    float Spd_old;
    float Rad;
    short Dir_y;
    short Dir_y_old;
};
class classPLAYER {
public:
    char pad0[2];
    unsigned char mId;
    char pad1[0x14 - 3];
    union {
        unsigned int i;
        unsigned char b[4];
    } m14;
    char pad2[0x20 - 0x18];
    unsigned long m20;
    char pad3[0xb2 - 0x28];
    short mDir;
    char pad4[0x448 - 0xb4];
    unsigned long mAttribute;
    char pad5[0x4ca - 0x450];
    signed char m4ca;
    char pad5a;
    signed char m4cc;
    char pad6[0x51c - 0x4cd];
    classCHARACTER *mpWeapon[2];
    char pad7[0x5d8 - 0x524];
    unsigned char m5d8;
    char pad8[0x690 - 0x5d9];
    unsigned int m690;
    char pad9[0x6a0 - 0x694];
    PL_MOVE_INPUT mInput_move;
    char pad10[0x6d0 - 0x6c0];
    short m6d0;
    char pad11[0x7b6 - 0x6d2];
    short m7b6;
    char pad12[0x7ec - 0x7b8];
    unsigned int mPad_on;
    char pad13[0x7f4 - 0x7f0];
    unsigned int m7f4;
};

extern "C" unsigned int Pl00_attack_ck(classPLAYER *, unsigned int);
extern "C" unsigned int Pl03_attack_ck(classPLAYER *, unsigned int);
extern "C" unsigned int Pl10_attack_ck(classPLAYER *, unsigned int);
extern "C" unsigned char Check_Round_Item_Num(void);
extern "C" unsigned int Pl_hide_shift_ck(classPLAYER *, unsigned int);
extern "C" int Pl_wait_param_set(classPLAYER *, int);
extern "C" unsigned int Pl_walk_ck(classPLAYER *);
extern "C" unsigned int Pl_run_ck(classPLAYER *);

extern unsigned char DAT_0055140d;
extern short DAT_00523302;

extern unsigned char DAT_0055140d;
extern short DAT_00523302;

#define ABS(x) ((x) < 0 ? -(x) : (x))

static inline unsigned int Pl_attack_ck(classPLAYER *pPl, unsigned int type)
{
    unsigned int ret;
    switch (pPl->mId) {
    case 0: case 1: case 2: case 4: case 5: case 6:
        ret = Pl00_attack_ck(pPl, type);
        break;
    case 3: case 10:
        ret = Pl03_attack_ck(pPl, type);
        break;
    case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23:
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
    pPl->m20 |= 0x8000000000000ULL;
    if ((pPl->m7f4 & 0x200000) && Check_Round_Item_Num()) return 1;
    return 0;
}

static inline int Pl_throw_ck(classPLAYER *pPl)
{
    if ((*(int *)0x552230 & 0x20000) == 0) return 0;
    if (pPl->m5d8 != 0) return 0;
    if (pPl->mPad_on & 0x100000) return 1;
    return 0;
}

static inline int Pl_lockon_param_set(classPLAYER *pPl, int rno, int flag, int mode)
{
    if (flag == 0) {
        pPl->m14.i = (rno << 8) + pPl->m14.b[0];
        goto ret0;
    }
    if (mode == 0)
        pPl->m14.i = 0x04002700 + pPl->m14.b[0];
    else
        pPl->m14.i = 0x04002800 + pPl->m14.b[0];
    pPl->m690 = (rno << 8) + pPl->m14.b[0];
    return 1;
ret0:
    return 0;
}

static inline int Pl_crouch_ck(classPLAYER *pPl)
{
    if (pPl->mAttribute & 0xc0) {
        if (!(*(int *)0x552230 & 0x40000)) {
            return 0;
        }
    } else {
        if (!(*(int *)0x552230 & 0x10000)) {
            return 0;
        }
    }
    if (pPl->m6d0) {
        return pPl->m6d0;
    }
    if (pPl->mPad_on & 0x800000) {
        return 1;
    }
    return 0;
}

static inline unsigned int Pl_guard_ck(classPLAYER *pPl)
{
    classCHARACTER *pWep_rh = pPl->mpWeapon[0];
    classCHARACTER *pWep_lh = pPl->mpWeapon[1];
    if (pPl->mAttribute & 0xc0)
        return 0;
    if ((pPl->mPad_on & 0x1000000) == 0)
        goto ret0;
    if (pWep_rh == 0)
        goto ret1;
    if (pWep_rh->m4e8 & 0x400000000UL)
        goto ret1;
    if (pWep_lh == 0)
        goto ret0;
    if ((pWep_lh->m4e8 & 0x20000000UL) == 0)
        goto ret0;
ret1:
    return 1;
ret0:
    return 0;
}

static inline unsigned int Pl_stepwalk_ck(classPLAYER *pPl)
{
    classCHARACTER *pWep_lh = pPl->mpWeapon[1];
    if ((pPl->mPad_on & 0x10000) == 0)
        goto ret0;
    if (pPl->mInput_move.Spd <= 2.0f)
        goto ret0;
    if ((pPl->mAttribute & 0xc0) == 0)
        return 1;
    if ((pPl->mPad_on & 0x400000) == 0)
        goto ret1;
    if (pWep_lh == 0)
        goto ret2;
    if ((pWep_lh->m4e8 & 0x800000000000UL) == 0)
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
    classCHARACTER *pWep_lh = pPl->mpWeapon[1];
    if ((pPl->mPad_on & 0x10000) == 0)
        goto ret0;
    if ((pPl->mAttribute & 0xc0) == 0)
        return 1;
    if ((pPl->mPad_on & 0x400000) == 0)
        goto ret1;
    if (pWep_lh == 0)
        goto ret2;
    if ((pWep_lh->m4e8 & 0x800000000000UL) == 0)
        goto ret2;
ret1:
    return 1;
ret2:
    return 2;
ret0:
    return 0;
}

// First-person camera: the stick pulled to the side or back turns the player.
static inline unsigned int Pl_fps_turn_ck(classPLAYER *pPl)
{
    if (pPl->m5d8 == 0)
        return 0;
    if (!(pPl->mPad_on & 0x10000) && pPl->mInput_move.Spd > 2.0f) {
        if (((pPl->mDir - 1024) & 0xfff) < 768)
            return 1;
        if (((pPl->mDir - pPl->mInput_move.Dir_y - 2304) & 0xfff) < 768)
            return 2;
    }
    return 0;
}

static inline unsigned int Pl_quickturn_ck(classPLAYER *pPl)
{
    if ((DAT_0055140d >> 2) == 3) {
        return 0;
    }
    if (ABS(DAT_00523302) > 256) {
        return 0;
    }
    if (pPl->m5d8) {
        return 0;
    }
    if (!(pPl->mPad_on & 0x10000) && pPl->mInput_move.Spd > 2.0f && !pPl->m4ca
        && ((pPl->mDir - pPl->mInput_move.Dir_y - 1792) & 0xfff) < 512) {
        return 1;
    }
    return 0;
}

unsigned int Pl_check_wait(classPLAYER *pPl)
{
    int flag;

    if (Pl_wait_param_set(pPl, 0))
        return 1;
    if (Pl_attack_ck(pPl, 0))
        return 1;
    if (Pl_search_ck(pPl)) {
        pPl->m14.i = pPl->m14.b[0] + 0x2100;
        return 1;
    }
    if (Pl_throw_ck(pPl)) {
        Pl_lockon_param_set(pPl, 43, pPl->m4cc >= 2, 0);
        return 1;
    }
    if (Pl_guard_ck(pPl)) {
        pPl->m14.i = pPl->m14.b[0] + 0x1b00;
        return 1;
    }
    if ((flag = Pl_stepwalk_ck(pPl)) != 0) {
        if (flag == 1)
            pPl->m14.i = pPl->m14.b[0] + 0x1d00;
        else
            pPl->m14.i = pPl->m14.b[0] + 0x1e00;
        return 1;
    }
    if ((flag = Pl_lockon_ck(pPl)) != 0) {
        if (flag == 1)
            Pl_lockon_param_set(pPl, 25, pPl->m4cc >= 2, 0);
        else
            Pl_lockon_param_set(pPl, 26, pPl->m4cc >= 2, 0);
        return 1;
    }
    if (Pl_crouch_ck(pPl)) {
        pPl->m14.i = pPl->m14.b[0] + 0x500;
        return 1;
    }
    if ((flag = Pl_hide_shift_ck(pPl, 0)) != 0) {
        if (flag == 1)
            pPl->m14.i = pPl->m14.b[0] + 0xf00;
        else
            pPl->m14.i = pPl->m14.b[0] + 0x1000c00;
        return 1;
    }
    if ((flag = Pl_fps_turn_ck(pPl)) != 0) {
        pPl->m14.i = ((flag - 1) << 24) + 0x1f00 + pPl->m14.b[0];
        return 1;
    }
    if (Pl_quickturn_ck(pPl)) {
        pPl->m14.i = pPl->m14.b[0] + 0x2000;
        return 1;
    }
    if ((flag = Pl_walk_ck(pPl)) != 0) {
        pPl->m14.i = ((flag - 1) << 24) + 0x100 + pPl->m14.b[0];
        return 1;
    }
    if ((flag = Pl_run_ck(pPl)) != 0) {
        pPl->m14.i = ((flag - 1) << 24) + 0x1700 + pPl->m14.b[0];
        return 1;
    }
    return 0;
}

#endif
