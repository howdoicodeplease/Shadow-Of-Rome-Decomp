// emf2_damage_guard_normal  0x37e1a0  (388 bytes)  from emf2.cpp
// classEMNPC_CORE::emf2_damage_guard_normal.  The plain emf2 guard, sibling of
// emf2_damage_guard_slide but without the m500 timer.  State 0 bumps m73a,
// sets m4c9 = 49, arms Com_damage_guard_efc_set(pEm, 1), and switches the
// motion to 0x170ade (m4) unless motion_no_get(m21c, 0) already reports 222.
// Case 0 falls through into the shared state-1 teardown.
//
// The teardown is identical to the slide sibling: Dir_move, the virtual m3(0)
// test, damage_quit, then emf2_avoid_check.  A non-zero check selects by
// condition-word bit 34: clear -> slot[9]=52/m738=1026; set -> slot[9]=40/
// m738=4097 when slot[0xc]==0, else slot[9]=41/m738=4353.  A zero check stores
// slot[0xb] = (slot[0xc] != 0).  The .sdata slot is 0x4b1ee8 (gp -27528).
//
// motion_no_get returns an unsigned char, so the 222 compare keeps retail's
// `andi v1,v0,0xff`; `int` happens to fold the same way, but the uchar return
// is the true signature.  Built with --gp 0x4b8a70.

extern unsigned char *DAT_004b1ee8 __attribute__((section(".sdata")));
extern unsigned char DAT_004e69e0[];

extern "C" void *get_pl_work_adr(void *, int, float (*)[4]);
extern "C" void Com_damage_guard_efc_set(void *, int);
extern "C" void damage_quit(void *, int);
extern "C" void Dir_move(short *, short, short);
extern "C" int emf2_avoid_check(void *);
extern "C" unsigned char motion_no_get(void *, unsigned int);

class classMOTION_SPLINE {
public:
    virtual void m0();
    virtual int m3(int);
    virtual void m4(int, int);
};

class classPLAYER {
public:
    char pad20[0x20];
    unsigned long mCondition;
};

class classEMNPC_CORE {
public:
    char pad20[0x20];
    unsigned long m20;
    char pad21c[0x21c - 0x28];
    classMOTION_SPLINE *m21c;
    char pad4c9[0x4c9 - 0x220];
    unsigned char m4c9;
    char pad4cd[0x4cd - 0x4ca];
    unsigned char m4cd;
    char pad4fe[0x4fe - 0x4ce];
    short m4fe;
    char pad73a[0x73a - 0x500];
    unsigned char m73a;
};

void emf2_damage_guard_normal(classEMNPC_CORE *pEm)
{
    classPLAYER *pPl = (classPLAYER *)get_pl_work_adr(DAT_004e69e0, 0, 0);
    switch (pEm->m73a) {
    case 0:
        pEm->m73a++;
        pEm->m4c9 = 49;
        Com_damage_guard_efc_set((void *)pEm, 1);
        unsigned char motion = motion_no_get((void *)pEm->m21c, 0);
        if (motion != 222)
            pEm->m21c->m4(0x170ade, 64);
    case 1:
        Dir_move((short *)((char *)pEm + 0xb2), pEm->m4fe, 0x1000);
        if (pEm->m21c->m3(0) != 0) {
            pEm->m4cd = 0;
            pEm->m4c9 = 0;
            damage_quit((void *)pEm, 1);
            if (emf2_avoid_check((void *)pEm) != 0) {
                unsigned long cond = pPl->mCondition;
                if ((cond & 0x400000000UL) != 0) {
                    if (DAT_004b1ee8[0xc] == 0) {
                        DAT_004b1ee8[9] = 40;
                        *(int *)((char *)pEm + 0x738) = 4097;
                    }
                    else {
                        DAT_004b1ee8[9] = 41;
                        *(int *)((char *)pEm + 0x738) = 4353;
                    }
                }
                else {
                    DAT_004b1ee8[9] = 52;
                    *(int *)((char *)pEm + 0x738) = 1026;
                }
            }
            else {
                DAT_004b1ee8[0xb] = DAT_004b1ee8[0xc] != 0;
            }
        }
        break;
    }
    pEm->m20 |= 0x20000000UL;
}
