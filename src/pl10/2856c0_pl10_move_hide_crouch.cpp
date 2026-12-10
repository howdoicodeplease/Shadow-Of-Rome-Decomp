// pl10_move_hide_crouch  0x2856c0  (308 bytes)  from pl10.cpp
// Crouching-hide sibling of pl10_move_hide.  Same two states, but state 0
// turns with step 512, plays the SE before the position reset, runs motion
// 0xad8, and the tail publishes 0xe0/0xa0 with condition bits 0x1181/0x181.

class classMOTION {
public:
    virtual void v0();
    virtual void v1();
    virtual void v4(int, int);
};

class classPLAYER {
public:
    char pad0[2];
    unsigned char mType;
    char pad1[0x16 - 3];
    unsigned char m16;
    unsigned char m17;
    char pad2[0x20 - 0x18];
    unsigned long mCondition;
    char pad3[0x90 - 0x28];
    float mPos[4];
    char pad4[0xb2 - 0xa0];
    short mDir_y;
    char pad5[0x21c - 0xb4];
    classMOTION *m21c;
    char pad6[0x7b0 - 0x220];
    int mHide_dir_y;
    char pad7[0x7ec - 0x7b4];
    unsigned int m7ec;
};

extern "C" int Dir_move__FPsss(short *, short, short);
extern "C" void Pos_set__FP14classOBJ_MODELfff(void *, float, float, float);
extern "C" void se_call__FUiUiPfUiScUc(unsigned int, unsigned int, float *,
                                       unsigned int, signed char, unsigned char);
extern "C" void com_wep_ex_motion_set__14classCHARACTERFii(void *, int, int);

unsigned int pl10_move_hide_crouch(classPLAYER *pPl)
{
    switch (pPl->m16) {
    case 0:
        if (pPl->m17 != 0) {
            Dir_move__FPsss(&pPl->mDir_y, (short)(pPl->mHide_dir_y - 2048), 512);
            if (pPl->mType == 23) {
                se_call__FUiUiPfUiScUc((0xa17 << 16) | 0xc00, (unsigned int)pPl,
                                       pPl->mPos, 0, 0, 0);
            }
            Pos_set__FP14classOBJ_MODELfff(pPl, 0.0f, 0.0f, -45.0f);
        }
        com_wep_ex_motion_set__14classCHARACTERFii(pPl, 4, 0xe6);
        pPl->m21c->v4(0xad8, 2048);
        pPl->m16 = pPl->m16 + 1;
    case 1:
    default:
        if ((pPl->m7ec & 0x100000) != 0) {
            *(int *)0x5233a4 = 0xe0;
            pPl->mCondition |= 0x1181;
        }
        else {
            *(int *)0x5233a4 = 0xa0;
            pPl->mCondition |= 0x181;
        }
        break;
    }
    return 0;
}
