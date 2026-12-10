// em23_damage_guard_slide  0x3d38d0  (456 bytes)  from em23.cpp
// classEMNPC_CORE::em23_damage_guard_slide.  State 0 arms the guard slide
// (motion id 65 instead of the invite's 100) and state 1 tears it down once
// the virtual `m3(0)` reports the motion end.  The teardown applies a
// m380/6 * free-block[0x27] threshold against m382, then either sets gp[9]=33
// and m738=257 (rng & 3 != 0) or runs em23_avoid_check/em23_avoid_think, or
// clears gp[0x2c].
//
// Case 0 has no break and falls through into the state-1 check, as in
// em23_damage_guard_invite.  The threshold needs:
//   - a local `p = DAT_004b1fe4` so the free-block base stays in a3 across
//     the RNG for the 0x27/0x09 accesses (the final 0x2c write deliberately
//     uses the global and reloads);
//   - an `int less = m382 < prod;` boolean local, so MWCC emits retail's
//     `slt v1,v1,a0` (overwriting m382) rather than `slt at,...`;
//   - the `m380 / 6` quotient (0x2aaaaaab is the signed divide-by-6 magic).
// The virtual motion class keeps one dummy virtual before m3/m4 (vtable
// offsets 12/16), and the ternary is `m24 != 0 ? 0x180 : 0x100` for movz.

extern unsigned char *DAT_004b1fe4 __attribute__((section(".sdata")));
extern unsigned char DAT_004e69e0[];

extern "C" void get_pl_work_adr(void *, int, float (*)[4]);
extern "C" void Com_damage_guard_efc_set(void *, int);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void damage_quit(void *, int);
extern "C" void Dir_move(short *, short, short);
extern "C" int em23_avoid_check(void *);
extern "C" void em23_avoid_think(void *, unsigned char);

class classMOTION_SPLINE {
public:
    virtual void m0();
    virtual int m3(int);
    virtual void m4(int, int);
    void frame_add_set(int, unsigned int);
};

class classEMNPC_CORE {
public:
    char pad20[0x20];
    unsigned long m20;
    char pad21c[0x21c - 0x28];
    classMOTION_SPLINE *m21c;
    char pad380[0x380 - 0x220];
    short m380;
    short m382;
    char pad4c9[0x4c9 - 0x384];
    unsigned char m4c9;
    char pad4cd[0x4cd - 0x4ca];
    unsigned char m4cd;
    char pad4fe[0x4fe - 0x4ce];
    short m4fe;
    char pad73b[0x73b - 0x500];
    unsigned char m73b;
};

void em23_damage_guard_slide(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        DAT_004b1fe4[0x2c]++;
        DAT_004b1fe4[0x08] = 1;
        pEm->m4c9 = 49;
        Com_damage_guard_efc_set((void *)pEm, 1);
        com_wep_ex_motion_set((void *)pEm, 4, 189);
        pEm->m21c->m4(65, 64);
        pEm->m21c->frame_add_set(DAT_004b1fe4[0x24] != 0 ? 0x180 : 0x100,
                                 0);
        Dir_move((short *)((char *)pEm + 0xb2), pEm->m4fe, 0x1000);
    case 1:
        if (pEm->m21c->m3(0) != 0) {
            pEm->m4cd = 0;
            pEm->m4c9 = 0;
            damage_quit((void *)pEm, 1);
            unsigned char *p = DAT_004b1fe4;
            int prod = (pEm->m380 / 6) * p[0x27];
            int less = pEm->m382 < prod;
            if (less == 0) {
                unsigned int rng = *(unsigned int *)0x4ec270;
                rng = ((rng << 1) + (rng >> 31) + 1) ^ 0x873ca9e5u;
                *(unsigned int *)0x4ec270 = rng;
                if ((rng & 3) != 0) {
                    p[9] = 33;
                    *(int *)((char *)pEm + 0x738) = 257;
                }
                else {
                    int v = em23_avoid_check((void *)pEm);
                    if (v != 0)
                        em23_avoid_think((void *)pEm, (unsigned char)v);
                    else
                        DAT_004b1fe4[0x2c] = 0;
                }
            }
        }
        break;
    }
    pEm->m20 |= 0x20000000UL;
}
