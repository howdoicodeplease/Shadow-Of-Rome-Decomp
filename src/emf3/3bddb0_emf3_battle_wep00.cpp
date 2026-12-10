// emf3_battle_wep00  0x3bddb0  (480 B)  from emf3.cpp
// No-weapon battle action selector.  With a target at +0x514 it reads the
// float at free+8 and picks an action from one of three 32-entry tables:
//   f > 1000.0   -> 0x484b20
//   f > 650.0    -> 0x484b00
//   otherwise    -> 0x484ae0
// The index is the 0x4ec270 LCG result & 0x1f.  It then copies m16 into
// free+0x15 when free+0x14 is already 1 (else the selected action), sets
// free+0x14 = 1, stores the action in m16, and clears m17/m739.  With no target
// it copies 0 instead of the action and clears m16 as well.
//
// The action tail MUST be duplicated inside each of the three threshold
// branches with an explicit return.  Hoisting it into one shared tail makes
// MWCC cross-jump the three identical copies into one block and the function
// shrinks to 400 bytes; the duplicated form is the retail 480.  The f14 test
// must be the negative form `if (f14 != 1) ... else ...`; the positive form
// inverts the beq/bne and swaps the copy/store paths.
//
// The action tables are link-time extern symbols (lui/addiu), not integer
// casts.  Verified byte-exact for both wep00 and wep01 (wep01 uses 800.0 for
// the first threshold and differs only in that constant).

class classEMNPC_EX {
public:
    char pad16[0x16];
    unsigned char s16;
    unsigned char s17;
    char pad514[0x514 - 0x18];
    void *m514;
    char pad739[0x739 - 0x518];
    unsigned char m739;
    char pad9a0[0x9a0 - 0x73a];
    char work[0x20];
};

extern unsigned char g_wep_ae0[];
extern unsigned char g_wep_b00[];
extern unsigned char g_wep_b20[];

void emf3_battle_wep00(classEMNPC_EX *pEm)
{
    char *p = (char *)pEm;
    char *pFree = p + 0x9a0;
    unsigned char action;
    if (pEm->m514 != 0) {
        float f = *(float *)(pFree + 8);
        if (f > 1000.0f) {
            unsigned int rng = *(unsigned int *)0x4ec270;
            rng = ((rng << 1) + (rng >> 31) + 1) ^ 0x873ca9e5u;
            *(unsigned int *)0x4ec270 = rng;
            action = g_wep_b20[rng & 0x1f];
            unsigned char f14 = *(unsigned char *)(pFree + 0x14);
            if (f14 != 1)
                *(unsigned char *)(pFree + 0x15) = action;
            else
                *(unsigned char *)(pFree + 0x15) = pEm->s16;
            *(unsigned char *)(pFree + 0x14) = 1;
            pEm->s16 = action;
            pEm->s17 = 0;
            pEm->m739 = 0;
            return;
        }
        else if (f > 650.0f) {
            unsigned int rng = *(unsigned int *)0x4ec270;
            rng = ((rng << 1) + (rng >> 31) + 1) ^ 0x873ca9e5u;
            *(unsigned int *)0x4ec270 = rng;
            action = g_wep_b00[rng & 0x1f];
            unsigned char f14 = *(unsigned char *)(pFree + 0x14);
            if (f14 != 1)
                *(unsigned char *)(pFree + 0x15) = action;
            else
                *(unsigned char *)(pFree + 0x15) = pEm->s16;
            *(unsigned char *)(pFree + 0x14) = 1;
            pEm->s16 = action;
            pEm->s17 = 0;
            pEm->m739 = 0;
            return;
        }
        else {
            unsigned int rng = *(unsigned int *)0x4ec270;
            rng = ((rng << 1) + (rng >> 31) + 1) ^ 0x873ca9e5u;
            *(unsigned int *)0x4ec270 = rng;
            action = g_wep_ae0[rng & 0x1f];
            unsigned char f14 = *(unsigned char *)(pFree + 0x14);
            if (f14 != 1)
                *(unsigned char *)(pFree + 0x15) = action;
            else
                *(unsigned char *)(pFree + 0x15) = pEm->s16;
            *(unsigned char *)(pFree + 0x14) = 1;
            pEm->s16 = action;
            pEm->s17 = 0;
            pEm->m739 = 0;
            return;
        }
    }
    else {
        unsigned char f14 = *(unsigned char *)(pFree + 0x14);
        if (f14 != 1)
            *(unsigned char *)(pFree + 0x15) = 0;
        else
            *(unsigned char *)(pFree + 0x15) = pEm->s16;
        *(unsigned char *)(pFree + 0x14) = 1;
        pEm->s16 = 0;
        pEm->s17 = 0;
        pEm->m739 = 0;
    }
}
