// emf3_battle_wep01  0x3bdbd0  (480 B)  from emf3.cpp
// Same selector as emf3_battle_wep00, with the first threshold at 800.0
// instead of 1000.0:
//   f > 800.0    -> 0x484b20
//   f > 650.0    -> 0x484b00
//   otherwise    -> 0x484ae0
// The action tail is duplicated inside each branch so MWCC does not
// cross-jump the three copies; see the wep00 note.  The f14 test is the
// negative form.  Verified byte-exact.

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

void emf3_battle_wep01(classEMNPC_EX *pEm)
{
    char *p = (char *)pEm;
    char *pFree = p + 0x9a0;
    unsigned char action;
    if (pEm->m514 != 0) {
        float f = *(float *)(pFree + 8);
        if (f > 800.0f) {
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
