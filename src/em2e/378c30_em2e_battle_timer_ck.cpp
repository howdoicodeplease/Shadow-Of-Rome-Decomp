// em2e_battle_timer_ck  0x378c30  (144 B)  from em2e.cpp
// classEMNPC_CORE::em2e_battle_timer_ck.  Returns 0 unless the state byte at
// pEm+0x9c8 is 1 and the byte at pEm+0x16 is not 49.  It then ticks down the
// short timer at pFree+0x1a (pFree = pEm+0x9a0) by 1, or by 10 while the float
// at pFree+0x4 is above 2500.0f, clamping at zero.  Always returns 0.
//
//   signed char add = (pFree->m4 > 2500.0f) ? 10 : 1;
//
// The ternary is required: the if/assign form keeps `add` in a different
// register and is eighteen words off.  The class must be named `classEMNPC_EX`
// to match the retail `__FP13classEMNPC_EX` symbol.  Verified byte-exact.

struct EM2E_FREE {
    char pad4[4];
    float m4;
    char pad1a[0x1a - 0x8];
    unsigned short m1a;
};

class classEMNPC_EX {
public:
    char pad16[0x16];
    unsigned char m16;
    char pad9a0[0x9a0 - 0x17];
    char m9a0[0x9c8 - 0x9a0];
    unsigned char m9c8;
};

unsigned char em2e_battle_timer_ck(classEMNPC_EX *pEm);

unsigned char em2e_battle_timer_ck(classEMNPC_EX *pEm)
{
    EM2E_FREE *pFree = (EM2E_FREE *)((char *)pEm + 0x9a0);
    if (pEm->m9c8 != 1)
        return 0;
    if (pEm->m16 == 49)
        return 0;
    signed char add = (pFree->m4 > 2500.0f) ? 10 : 1;
    if (add < pFree->m1a)
        pFree->m1a -= add;
    else
        pFree->m1a = 0;
    return 0;
}
