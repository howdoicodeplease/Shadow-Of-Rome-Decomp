// em23_die  0x3d35d0  (416 bytes)  from em23.cpp
// NPC-23 death: state 0 has a nested two-state counter; the first phase bails
// early when (mCondition2 | mCondition2_old) has bit 3, otherwise schedules
// SE 0x100090f once (flagging bit 15 of the 0x3a6 halfword), motion 4/0xb0,
// motion 0xad3 and spline frame add 0xc0; the second phase waits on the
// virtual.  State 1 queues the kill and clears 0x4cd; state 2 is empty.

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
    unsigned char m17;
    char pad2[0x30 - 0x18];
    unsigned long mCondition2;
    unsigned long mCondition2_old;
    char pad3[0x21c - 0x40];
    classMOTION *m21c;
    char pad4[0x3a6 - 0x220];
    short m3a6;
    char pad5[0x4cd - 0x3a8];
    signed char m4cd;
    char pad6[0x71e - 0x4ce];
    unsigned char m71e;
};

extern "C" void se_call_setid_com__FUiUiUcUcPfUiScUc(unsigned int, unsigned int,
                                                    unsigned char, unsigned char,
                                                    float *, unsigned int,
                                                    signed char, unsigned char);
extern "C" void com_wep_ex_motion_set__14classCHARACTERFii(void *, int, int);
extern "C" void frame_add_set__18classMOTION_SPLINEFiUi(void *, int, unsigned int);
extern "C" void kill_set__14classENEMY_MANFP15classEMNPC_CORE(void *, void *);
extern "C" void Set_SOR_Dead_blood__FP14classCHARACTERUc(void *, unsigned char);
extern char DAT_004e7ce0;

void em23_die(classEMNPC_EX *p)
{
    p->mCondition2 |= 4UL << 32;
    switch (p->m16) {
    case 0:
        switch (p->m17) {
        case 0:
            if (((p->mCondition2 | p->mCondition2_old) & 8) != 0) {
                p->m16 = p->m16 + 1;
                break;
            }
            p->m17 = p->m17 + 1;
            p->m4cd = -1;
            if ((p->m3a6 & 0x8000) == 0) {
                se_call_setid_com__FUiUiUcUcPfUiScUc(
                    (0x100 << 16) | 0x90f, (unsigned int)p, p->mGroup, p->mId,
                    (float *)((char *)p + 0x90), 0, 0, 0);
                p->m3a6 |= 0x8000;
            }
            com_wep_ex_motion_set__14classCHARACTERFii(p, 4, 0xb0);
            p->m21c->v4(0xad3, 0x40040);
            frame_add_set__18classMOTION_SPLINEFiUi(p->m21c, 0xc0, 0);
            break;
        case 1:
            if (p->m21c->v1(0) != 0) {
                p->m16 = p->m16 + 1;
            }
            break;
        }
        break;
    case 1:
        p->m16 = p->m16 + 1;
        p->m4cd = -1;
        kill_set__14classENEMY_MANFP15classEMNPC_CORE(&DAT_004e7ce0, p);
        Set_SOR_Dead_blood__FP14classCHARACTERUc(p, 0);
        break;
    case 2:
        break;
    }
}
