// emf3_battle_mode_ck  0x3bdaf0  (216 B)  from emf3.cpp
// Mode-change gate for the EMF3 no-weapon battle.  Returns 0 when m16 is 51.
// Otherwise, when the pointer at +0x51c is non-null it acts only if the byte at
// +0x738 is 2, storing state word 0x101; when +0x51c is null it acts only if
// +0x738 is 1, storing 0x102.  Both actions copy m16 into free+0x15 when
// free+0x14 is already 1 (otherwise free+0x15 = 0), set free+0x14 = 1, clear
// m16/m17/m739, and return 1.  No action returns 0.
//
// The load of free+0x14 must use the pEm base (`p + 0x9b4`) while the stores
// use a separate `w = p + 0x9a0` pointer.  Declaring `w` up front makes MWCC
// load through w+0x14 and hoist the addiu; keeping the load on pEm and
// introducing w only for the stores puts `addiu a2,a0,2464` in the branch
// delay slot, matching retail at 3bdb30/3bdb80.  The f14 test must be written
// `if (f14 != 1) f15 = 0; else f15 = s16;`; the positive form inverts the
// beq/bne and swaps the two stores.  The +0x738 byte compare and 32-bit
// 0x101/0x102 store alias the same address, so they use explicit casts.
// Verified byte-exact.

class classEMNPC_EX {
public:
    char pad16[0x16];
    unsigned char s16;
    unsigned char s17;
    char pad51c[0x51c - 0x18];
    int m51c;
    char pad738[0x738 - 0x520];
    int m738;
    char pad9a0[0x9a0 - 0x73c];
    char work[0x18];
};

unsigned char emf3_battle_mode_ck(classEMNPC_EX *pEm)
{
    if (pEm->s16 == 51)
        return 0;
    char *p = (char *)pEm;
    if (pEm->m51c != 0) {
        if (*(unsigned char *)(p + 0x738) == 2) {
            unsigned char f14 = *(unsigned char *)(p + 0x9b4);
            char *w = p + 0x9a0;
            if (f14 != 1)
                *(unsigned char *)(w + 0x15) = 0;
            else
                *(unsigned char *)(w + 0x15) = pEm->s16;
            *(unsigned char *)(w + 0x14) = 1;
            pEm->s16 = 0;
            pEm->s17 = 0;
            *(unsigned char *)(p + 0x739) = 0;
            pEm->m738 = 0x101;
            return 1;
        }
    }
    else if (*(unsigned char *)(p + 0x738) == 1) {
        unsigned char f14 = *(unsigned char *)(p + 0x9b4);
        char *w = p + 0x9a0;
        if (f14 != 1)
            *(unsigned char *)(w + 0x15) = 0;
        else
            *(unsigned char *)(w + 0x15) = pEm->s16;
        *(unsigned char *)(w + 0x14) = 1;
        pEm->s16 = 0;
        pEm->s17 = 0;
        *(unsigned char *)(p + 0x739) = 0;
        pEm->m738 = 0x102;
        return 1;
    }
    return 0;
}
