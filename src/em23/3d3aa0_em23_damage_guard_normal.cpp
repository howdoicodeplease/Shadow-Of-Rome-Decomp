// em23_damage_guard_normal  0x3d3aa0  (544 bytes)  from em23.cpp
// classEMNPC_CORE::em23_damage_guard_normal.  Third sibling of the damage-guard
// family.  State 0 arms the guard with motion id 221 and starts a `m500` timer
// at -2.0f; state 1 runs the timer up to 0.0f in 0.1f steps while calling
// Pos_set, then the usual threshold/RNG teardown shared with `slide`/`invite`.
//
// The f14 detail that pins this function: Pos_set is the *three-float*
// Pos_set__FP14classOBJ_MODELfff, and the third argument is the timer value
// itself - `Pos_set(pEm, 0.0f, 0.0f, pEm->m500)`.  MWCC therefore loads m500
// straight into f14 (the third float argument register), and the
// `if (pEm->m500 != 0.0f)` compare reuses it: `lwc1 f14,0x500(s0);
// c.eq.s f12,f14`.  A two-float prototype emits `lwc1 f0` and is exactly two
// words off.  The call delay slot only copies f13 = f12 (arg 2), confirming
// arg 3 is already live in f14.
//
// Case 0 falls through into state 1 as in the other siblings.  The teardown
// keeps the `int less = m382 < prod;` boolean local (slt v1, not slt at) and
// the local `p = DAT_004b1fe4` for the 0x27/0x09 accesses, while the final
// 0x2c write uses the global and reloads.

extern unsigned char *DAT_004b1fe4 __attribute__((section(".sdata")));
extern unsigned char DAT_004e69e0[];

extern "C" void get_pl_work_adr(void *, int, float (*)[4]);
extern "C" void Com_damage_guard_efc_set(void *, int);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void damage_quit(void *, int);
extern "C" void Dir_move(short *, short, short);
extern "C" int em23_avoid_check(void *);
extern "C" void em23_avoid_think(void *, unsigned char);
extern "C" void Pos_set(void *, float, float, float);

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
    float m500;
    char pad73b[0x73b - 0x504];
    unsigned char m73b;
};

void em23_damage_guard_normal(classEMNPC_CORE *pEm)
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
        pEm->m21c->m4(221, 64);
        pEm->m21c->frame_add_set(DAT_004b1fe4[0x24] != 0 ? 0x180 : 0x100,
                                 0);
        pEm->m500 = -2.0f;
    case 1:
        if (pEm->m500 != 0.0f) {
            Pos_set((void *)pEm, 0.0f, 0.0f, pEm->m500);
            pEm->m500 += 0.1f;
            if (pEm->m500 > 0.0f)
                pEm->m500 = 0.0f;
        }
        Dir_move((short *)((char *)pEm + 0xb2), pEm->m4fe, 0x1000);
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
                    int result = em23_avoid_check((void *)pEm);
                    if (result != 0)
                        em23_avoid_think((void *)pEm,
                                         (unsigned char)result);
                    else
                        DAT_004b1fe4[0x2c] = 0;
                }
            }
        }
        break;
    }
    pEm->m20 |= 0x20000000UL;
}
