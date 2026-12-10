// Recovered from pl_common.cpp: Pl_check_quickturn at 0x167090, 1504 bytes.
// fable2 clean C; uses #pragma inline_depth(8)

// Recovered from pl_common.cpp: Pl_check_quickturn at 0x167090, 1504 bytes.
// From frame 17 of the quick turn the player may attack, aim, lock on, walk
// or run again (standing), or go to the crouch turn or stand up (crouching).
// A cancel finishes the half turn on the motion root at once.

#ifndef RECOVERED_PL_CHECK_QUICKTURN_CPP
#define RECOVERED_PL_CHECK_QUICKTURN_CPP

#pragma inline_depth(8)

class classMOTION_SPLINE;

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
    char pad4a[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;
    char pad4[0x448 - 0x220];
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
extern "C" unsigned int Pl_run_ck(classPLAYER *);
extern "C" unsigned int Pl_walk_ck(classPLAYER *);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" int Dir_value_get(int);
extern "C" void null_dir_y_hosei(classMOTION_SPLINE *, short);
extern "C" void move_sub_rotate_y(classMOTION_SPLINE *, short, unsigned int);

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

// Crouching with the stick pushed: 1 turns on the spot, 2 (first-person
// camera, stick straight back) is a crouched quick turn.
static inline unsigned int Pl_crouch_turn_ck(classPLAYER *pPl)
{
    if (pPl->mInput_move.Spd > 2.0f && Pl_crouch_ck(pPl)) {
        if (pPl->m5d8 == 0)
            return 1;
        if (ABS(Dir_value_get(pPl->mDir - pPl->mInput_move.Dir_y + 2048)) >= 1024)
            return 1;
        if (ABS(Dir_value_get(pPl->mDir - pPl->mInput_move.Dir_y + 2048)) <= 256)
            return 2;
    }
    return 0;
}

unsigned int Pl_check_quickturn(classPLAYER *pPl)
{
    unsigned int ret;

    ret = 0;
    if (frame_no_get(pPl->mpMotion, 0) > 16) {
        if (Pl_attack_ck(pPl, 1)) {
            ret = 1;
        } else {
            switch (pPl->m14.b[3]) {
            case 0:
                if ((ret = Pl_throw_ck(pPl)) != 0) {
                    Pl_lockon_param_set(pPl, 43, pPl->m4cc >= 2, 0);
                } else if ((ret = Pl_lockon_ck(pPl)) != 0) {
                    Pl_lockon_param_set(pPl, 25, pPl->m4cc >= 2, 0);
                } else if ((ret = Pl_walk_ck(pPl)) != 0) {
                    pPl->m14.i = pPl->m14.b[0] + 0x100;
                } else if ((ret = Pl_run_ck(pPl)) != 0) {
                    pPl->m14.i = ((ret - 1) << 24) + 0x1700 + pPl->m14.b[0];
                }
                break;
            case 1:
                if ((ret = Pl_crouch_turn_ck(pPl)) != 0) {
                    pPl->m14.i = pPl->m14.b[0] + 0x300;
                } else if ((ret = Pl_crouch_ck(pPl) ^ 1) != 0) {
                    pPl->m14.i = pPl->m14.b[0] + 0x1000500;
                }
                break;
            }
        }
    }
    if (ret) {
        null_dir_y_hosei(pPl->mpMotion, (pPl->mDir + 2048) & 0xfff);
        move_sub_rotate_y(pPl->mpMotion, 2048, 0);
    }
    return ret;
}

#endif
