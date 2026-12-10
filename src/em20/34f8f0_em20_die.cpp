// em20_die  0x34f8f0  (528 bytes)  from em20.cpp
// Five-state NPC die.  State 0 either (condition bit 3 set) picks motion
// 0xfff1e75/0xfff1e74 from Em00_down_ud_check and jumps to state 3, or runs
// Human_motion_set(p, 20, 10, 64), sets 0x7c7, enters state 1 and schedules SE
// 0x100090f once.  State 1 waits on the virtual; state 2 queues the kill and
// blood (1) unless 0x71e is 4 and falls into state 3, which sets bit 0x8000 of
// the global at 0x4ea16c and 0x7c7; state 4 pins 16UL << 32.

class classMOTION {
public:
    virtual void v0();
    virtual int v1(int);
    virtual void v4(int, int);
};

class classEMNPC_EX {
public:
    char pad0[1];
    unsigned char mGroup;
    unsigned char mId;
    char pad1[0x16 - 3];
    unsigned char m16;
    char pad2[0x30 - 0x17];
    unsigned long mCondition2;
    unsigned long mCondition2_old;
    char pad3[0x21c - 0x40];
    classMOTION *m21c;
    char pad4[0x3a6 - 0x220];
    short m3a6;
    char pad5[0x71e - 0x3a8];
    unsigned char m71e;
    char pad6[0x7c7 - 0x71f];
    signed char m7c7;
};

extern "C" void Human_motion_set__FP13classEMNPC_EXUiUiUi(void *, unsigned int,
                                                          unsigned int, unsigned int);
extern "C" int Em00_down_ud_check__FP14classCHARACTER(void *);
extern "C" void se_call_setid_com__FUiUiUcUcPfUiScUc(unsigned int, unsigned int,
                                                    unsigned char, unsigned char,
                                                    float *, unsigned int,
                                                    signed char, unsigned char);
extern "C" void frame_add_set__18classMOTION_SPLINEFiUi(void *, int, unsigned int);
extern "C" void kill_set__14classENEMY_MANFP15classEMNPC_CORE(void *, void *);
extern "C" void Set_SOR_Dead_blood__FP14classCHARACTERUc(void *, unsigned char);
extern int DAT_004ea16c;
extern char DAT_004e7ce0;

void em20_die(classEMNPC_EX *p)
{
    p->mCondition2 |= 4UL << 32;
    switch (p->m16) {
    case 0:
        if (((p->mCondition2 | p->mCondition2_old) & 8) != 0) {
            int ud_type = Em00_down_ud_check__FP14classCHARACTER(p);
            if (ud_type != 0) {
                p->m21c->v4((0xfff << 16) | 0x1e75, 0x40000);
            }
            else {
                p->m21c->v4((0xfff << 16) | 0x1e74, 0x40000);
            }
            p->m16 = 3;
            break;
        }
        Human_motion_set__FP13classEMNPC_EXUiUiUi(p, 20, 10, 64);
        p->m7c7 = 1;
        p->m16 = 1;
        if ((p->m3a6 & 0x8000) == 0) {
            se_call_setid_com__FUiUiUcUcPfUiScUc(
                (0x100 << 16) | 0x90f, (unsigned int)p, p->mGroup, p->mId,
                (float *)((char *)p + 0x90), 0, 0, 0);
            p->m3a6 |= 0x8000;
        }
    case 1:
        p->m7c7 = 1;
        if (p->m21c->v1(0) != 0) {
            frame_add_set__18classMOTION_SPLINEFiUi(p->m21c, 0, 0);
            p->m16 = 2;
        }
        break;
    case 2:
        p->m7c7 = 1;
        p->m16 = 3;
        if (p->m71e != 4) {
            kill_set__14classENEMY_MANFP15classEMNPC_CORE(&DAT_004e7ce0, p);
            Set_SOR_Dead_blood__FP14classCHARACTERUc(p, 1);
        }
    case 3:
        p->m7c7 = 1;
        DAT_004ea16c |= 0x8000;
        p->m16 = 4;
    case 4:
        p->m7c7 = 1;
        p->mCondition2 |= 16UL << 32;
        break;
    }
}
