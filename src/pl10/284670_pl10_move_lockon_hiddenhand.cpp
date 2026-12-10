// pl10_move_lockon_hiddenhand  0x284670  (176 bytes)  from pl10.cpp
// Hidden-hand lock-on leaf: state 0 computes and installs the weapon-ex motion
// (the second argument is 1), runs motion 0xa35 with 80, sets spline frame add
// 0x100, then ORs 0x14000001 into the 64-bit condition word.

class classMOTION {
public:
    virtual void v0();
    virtual void v1();
    virtual void v4(int, int);
};

class classPLAYER {
public:
    char pad0[0x16];
    unsigned char m16;
    char pad1[0x20 - 0x17];
    unsigned long mCondition;
    char pad2[0x21c - 0x28];
    classMOTION *m21c;
};

extern "C" int com_wep_ex_motion_calc__14classCHARACTERFi(void *, int);
extern "C" void com_wep_ex_motion_set__14classCHARACTERFii(void *, int, int);
extern "C" void frame_add_set__18classMOTION_SPLINEFiUi(void *, int, unsigned int);

unsigned int pl10_move_lockon_hiddenhand(classPLAYER *pPl)
{
    *(int *)0x5233a4 = 16;
    switch (pPl->m16) {
    case 0:
        com_wep_ex_motion_set__14classCHARACTERFii(
            pPl, com_wep_ex_motion_calc__14classCHARACTERFi(pPl, 1), 0);
        pPl->m21c->v4(0xa35, 80);
        frame_add_set__18classMOTION_SPLINEFiUi(pPl->m21c, 0x100, 0);
        pPl->m16 = pPl->m16 + 1;
        break;
    case 1:
        break;
    }
    pPl->mCondition |= 0x14000001;
    return 0;
}
