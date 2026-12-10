// npc11_die  0x3d21b0  (312 bytes)  from npc11.cpp
// NPC-11 death leaf: same three-state shape as emf5_die, with motion 0xad3,
// damage SE 0x7010a0a, and an extra se_call 0x1490b00 gated on bit 1 of the
// 64-bit word at 0x460.  No global 0x4ea168 update.

class classMOTION {
public:
    virtual void v0();
    virtual int v1(int);
    virtual void v4(int, int);
};

class classEMNPC_EX {
public:
    char pad0[0x16];
    unsigned char m16;
    char pad1[0x30 - 0x17];
    unsigned long mCondition2;
    char pad2[0x21c - 0x38];
    classMOTION *m21c;
    char pad3[0x460 - 0x220];
    unsigned long m460;
};

extern "C" void Call_dmg_se__FP14classCHARACTERUiUc(void *, unsigned int, unsigned char);
extern "C" void frame_add_set__18classMOTION_SPLINEFiUi(void *, int, unsigned int);
extern "C" void kill_set__14classENEMY_MANFP15classEMNPC_CORE(void *, void *);
extern "C" void Set_SOR_Dead_blood__FP14classCHARACTERUc(void *, unsigned char);
extern "C" void dead_start__15classEMNPC_COREFv(void *);
extern "C" void se_call__FUiUiPfUiScUc(unsigned int, unsigned int, float *,
                                       unsigned int, signed char, unsigned char);
extern char DAT_004e7ce0;

void npc11_die(classEMNPC_EX *p)
{
    p->mCondition2 |= 4UL << 32;
    switch (p->m16) {
    case 0:
        *(signed char *)((char *)p + 0x4cd) = -1;
        p->m21c->v4(0xad3, 64);
        Call_dmg_se__FP14classCHARACTERUiUc(p, (0x701 << 16) | 0xa0a, 0);
        if ((p->m460 & 2) != 0) {
            se_call__FUiUiPfUiScUc((0x149 << 16) | 0xb00, (unsigned int)p,
                                   (float *)((char *)p + 0x90), 0, 0, 0);
        }
        p->m16 = p->m16 + 1;
        break;
    case 1:
        if (p->m21c->v1(0) != 0) {
            frame_add_set__18classMOTION_SPLINEFiUi(p->m21c, 0, 0);
            kill_set__14classENEMY_MANFP15classEMNPC_CORE(&DAT_004e7ce0, p);
            Set_SOR_Dead_blood__FP14classCHARACTERUc(p, 0);
            p->m16 = p->m16 + 1;
        }
        break;
    case 2:
        dead_start__15classEMNPC_COREFv(p);
        break;
    }
}
