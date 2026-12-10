// Recovered from pl_common.cpp: Pl_check_step at 0x168480, 600 bytes.
// group3 clean C

#ifndef RECOVERED_PL_CHECK_STEP_CPP
#define RECOVERED_PL_CHECK_STEP_CPP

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

extern "C" unsigned int Pl00_attack_ck__FP11classPLAYERUi(classPLAYER *, unsigned int);
extern "C" unsigned int Pl03_attack_ck__FP11classPLAYERUi(classPLAYER *, unsigned int);
extern "C" unsigned int Pl10_attack_ck__FP11classPLAYERUi(classPLAYER *, unsigned int);
extern "C" unsigned char Check_Round_Item_Num__Fv(void);
extern "C" int Dir_diff_get__Fii(int, int);

#define ABS(x) ((x) < 0 ? -(x) : (x))

static inline unsigned int Pl_attack_ck(classPLAYER *pPl, unsigned int type)
{
    unsigned int ret;
    switch (pPl->mId) {
    case 0: case 1: case 2: case 4: case 5: case 6:
        ret = Pl00_attack_ck__FP11classPLAYERUi(pPl, type);
        break;
    case 3: case 10:
        ret = Pl03_attack_ck__FP11classPLAYERUi(pPl, type);
        break;
    case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23:
        ret = Pl10_attack_ck__FP11classPLAYERUi(pPl, type);
        break;
    default:
        ret = 0;
        break;
    }
    return ret;
}

static inline unsigned int Pl_turn_ck(classPLAYER *pPl)
{
    if (pPl->m14.b[1] != 0x1c && (pPl->mAttribute & 0xc0)) return 0;
    if ((pPl->mPad_on & 0x10000) == 0) goto ret0;
    if (pPl->mPad_on & 0xc00000) goto ret0;
    if (pPl->m4ca) goto ret0;
    if (pPl->m4cc == 3) goto ret0;
    if (pPl->mInput_move.Spd <= 2.0f) goto ret0;
    return 1;
ret0:
    return 0;
}

extern "C" void Pl_wait_param_set__FP11classPLAYERi(classPLAYER *, int);

unsigned int Pl_check_step(classPLAYER *pPl)
{
    unsigned int type;
    if (pPl->mInput_move.Spd > 9.0f) {
        short dir = ABS(Dir_diff_get__Fii(pPl->mDir, pPl->mInput_move.Dir_y));
        if (dir < 512) type = 2;
        else if (dir > 1536) type = 3;
        else type = 1;
    } else {
        type = 1;
    }
    if (Pl_attack_ck(pPl, type)) return 1;
    if (!Pl_turn_ck(pPl)) {
        Pl_wait_param_set__FP11classPLAYERi(pPl, 0);
        return 1;
    }
    return 0;
}

#endif
