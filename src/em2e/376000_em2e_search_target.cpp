// em2e_search_target  0x376000  (136 B)  from em2e.cpp
// Updates the target state byte at pFree+0x24 (pFree = pEm+0x9a0).
// If pEm->m9a4 < 800.0f + pEm->m9a8, selects the player (state 1).  Otherwise
// follows the pointer at pFree+0x48: null selects nothing (state 0); bit 3 of
// the pointed object's +0x30 word selects that object (state 2); otherwise the
// player again (state 1).  Always returns 0.
//
// The pEm2 test must be positive (`if (pEm2 != 0) { ... } else { ... }`);
// writing `if (pEm2 == 0)` first inverts the beqz/bnez and the layout is 16
// words off.  m514 is a void* because it stores both the player and the
// followed object.  Verified byte-exact.

class classPLAYER {
};

class classEMNPC_EX {
public:
    char pad0[0x514];
    void *m514;
    char pad1[0x9a4 - 0x518];
    float m9a4;
    float m9a8;
};

unsigned char em2e_search_target(classEMNPC_EX *pEm)
{
    char *pFree = (char *)pEm + 0x9a0;
    classPLAYER *pPl = (classPLAYER *)*(int *)0x4e6e60;
    if (pEm->m9a4 < 800.0f + pEm->m9a8) {
        pEm->m514 = pPl;
        pFree[0x24] = 1;
    }
    else {
        classEMNPC_EX *pEm2 = *(classEMNPC_EX **)(pFree + 0x48);
        if (pEm2 != 0) {
            if (*(long *)((char *)pEm2 + 0x30) & 8) {
                pEm->m514 = pEm2;
                pFree[0x24] = 2;
            }
            else {
                pEm->m514 = pPl;
                pFree[0x24] = 1;
            }
        }
        else {
            pEm->m514 = 0;
            pFree[0x24] = 0;
        }
    }
    return 0;
}
