// Recovered from pl10.cpp: pl10_move_hide_crouch_walk at 0x285430, 656 bytes.
// group3 clean C

#ifndef RECOVERED_PL10_MOVE_HIDE_CROUCH_WALK_CPP
#define RECOVERED_PL10_MOVE_HIDE_CROUCH_WALK_CPP

class classOBJ_MODEL;

class classMOTION {
public:
    virtual void v0();
    virtual int v1(int);
    virtual void v4(int, int);
    char pad4[0x34 - 4];
    unsigned int mFlag;
};

struct ACT_ATR {
    char pad0[0x3c];
    int mDir;
};

class classACT_ATR {
public:
    ACT_ATR *act_atr_check(unsigned char, unsigned char, unsigned char, unsigned char);
};

class classPLAYER {
public:
    char pad0[0x14];
    unsigned char mRno0;
    char pad1[0x16 - 0x15];
    unsigned char m16;
    unsigned char m17;
    char pad2[0x20 - 0x18];
    unsigned long mCondition;
    char pad3[0xb2 - 0x28];
    short mDir;
    char pad3b[0x21c - 0xb4];
    classMOTION *m21c;
    char pad4[0x6bc - 0x220];
    short mHide_dir;
    char pad5[0x7b0 - 0x6be];
    int m7b0;
    char pad6[0x7ec - 0x7b4];
    unsigned int m7ec;
};

extern classACT_ATR DAT_004e8080;
extern "C" void com_wep_ex_motion_set__14classCHARACTERFii(classPLAYER *, int, int);
extern "C" int Dir_diff_get__Fii(int, int);
extern "C" int Dir_move__FPsss(short *, short, short);
extern "C" void Pos_set__FP14classOBJ_MODELfff(classPLAYER *, float, float, float);
extern "C" void pl10_move_hide_walk_sub__FP11classPLAYERi(classPLAYER *, int);

#define ABS(x) ((x) < 0 ? -(x) : (x))

unsigned int pl10_move_hide_crouch_walk(classPLAYER *pPl)
{
    ACT_ATR *pAtr;
    switch (pPl->m16) {
    case 0:
        com_wep_ex_motion_set__14classCHARACTERFii(pPl, 4, 230);
        if (pPl->m17 == 0)
            pPl->m21c->v4(0xae7, 0x840);
        else
            pPl->m21c->v4(0xad9, 0x840);
        pPl->m21c->mFlag |= 8;
        pPl->m16++;
    case 1:
        if ((pAtr = DAT_004e8080.act_atr_check(0, 2, 9, 255)) != 0) {
            if (ABS(Dir_diff_get__Fii(pPl->mHide_dir, pAtr->mDir)) < 0x400) {
                if (Dir_diff_get__Fii(pPl->mDir, pAtr->mDir) > 0)
                    *(unsigned int *)&pPl->mRno0 = pPl->mRno0 + 0x1300;
                else
                    *(unsigned int *)&pPl->mRno0 = pPl->mRno0 + 0x1001300;
                break;
            }
        } else if ((pAtr = DAT_004e8080.act_atr_check(0, 2, 8, 255)) != 0) {
            if (ABS(Dir_diff_get__Fii(pPl->mHide_dir, pAtr->mDir)) < 0x400) {
                if (Dir_diff_get__Fii(pPl->mDir, pAtr->mDir) > 0)
                    *(unsigned int *)&pPl->mRno0 = pPl->mRno0 + 0x2001300;
                else
                    *(unsigned int *)&pPl->mRno0 = pPl->mRno0 + 0x3001300;
                break;
            }
        } else {
            pl10_move_hide_walk_sub__FP11classPLAYERi(pPl, 1);
        }
        Pos_set__FP14classOBJ_MODELfff(pPl, 0.0f, 0.0f, -0.5f);
        Dir_move__FPsss(&pPl->mDir, pPl->m7b0 - 0x800, 8);
        break;
    }
    if ((pPl->m7ec & 0x100000) != 0) {
        *(int *)0x5233a4 = 0xe0;
        pPl->mCondition |= 0x1182;
    } else {
        *(int *)0x5233a4 = 0xa0;
        pPl->mCondition |= 0x182;
    }
    return 0;
}

#endif
