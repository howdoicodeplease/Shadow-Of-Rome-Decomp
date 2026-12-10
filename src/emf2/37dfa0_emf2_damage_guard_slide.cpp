// emf2_damage_guard_slide  0x37dfa0  (508 bytes)  from emf2.cpp
// classEMNPC_CORE::emf2_damage_guard_slide.  emf2 sibling of the em23 damage
// guard.  State 0 (state byte m73a at +0x73a) arms the guard with motion id
// 2783 (0xadf), com_wep_ex_motion_set(pEm, 4, 0), frame_add_set(224, 0) and a
// -10.0f timer in m500; case 0 falls through into the timer state.
//
// State 1 runs the m500 timer toward 0.0f with `Pos_set(pEm, 0, 0, m500)` (the
// three-float Pos_set, so m500 lives in f14), clamps at 0.0f, and then forces
// m500 to zero once `frame_no_get(m21c, 0) > 15` (unsigned: retail's
// `sltiu at,v0,16`).  The teardown calls emf2_avoid_check; when it returns
// non-zero, condition-word bit 34 selects the reply: clear -> slot[9]=52 and
// m738=1026; set -> slot[9]=40/m738=4097 when slot[0xc]==0, else
// slot[9]=41/m738=4353.  When the check returns zero,
// slot[0xb] = (slot[0xc] != 0).
//
// All slot accesses use the .sdata pointer at 0x4b1ee8 (gp -27528), distinct
// from em23's 0x4b1fe4.  The outer bit-set branch must be written first so
// retail lays out the 52/1026 block last behind `beqz v1`.  Built with
// --gp 0x4b8a70.

extern unsigned char *DAT_004b1ee8 __attribute__((section(".sdata")));
extern unsigned char DAT_004e69e0[];

extern "C" void *get_pl_work_adr(void *, int, float (*)[4]);
extern "C" void Com_damage_guard_efc_set(void *, int);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void damage_quit(void *, int);
extern "C" void Dir_move(short *, short, short);
extern "C" int emf2_avoid_check(void *);
extern "C" unsigned int frame_no_get(void *, unsigned int);
extern "C" void Pos_set(void *, float, float, float);

class classMOTION_SPLINE {
public:
    virtual void m0();
    virtual int m3(int);
    virtual void m4(int, int);
    void frame_add_set(int, unsigned int);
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
    float m500;
    char pad73a[0x73a - 0x504];
    unsigned char m73a;
};

void emf2_damage_guard_slide(classEMNPC_CORE *pEm)
{
    classPLAYER *pPl = (classPLAYER *)get_pl_work_adr(DAT_004e69e0, 0, 0);
    switch (pEm->m73a) {
    case 0:
        pEm->m73a++;
        pEm->m4c9 = 49;
        Com_damage_guard_efc_set((void *)pEm, 1);
        com_wep_ex_motion_set((void *)pEm, 4, 0);
        pEm->m21c->m4(2783, 64);
        pEm->m21c->frame_add_set(224, 0);
        pEm->m500 = -10.0f;
    case 1:
        if (pEm->m500 != 0.0f) {
            Pos_set((void *)pEm, 0.0f, 0.0f, pEm->m500);
            pEm->m500 += 0.1f;
            if (pEm->m500 > 0.0f)
                pEm->m500 = 0.0f;
            if ((unsigned int)frame_no_get((void *)pEm->m21c, 0) > 15)
                pEm->m500 = 0.0f;
        }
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
