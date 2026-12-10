// em2e_area_search_ck  0x379180  (116 B)  from em2e.cpp
// TU-mode recovery.  Retail keeps pFree in t0 across the em2e_set_action call
// because the callee is static and does not clobber t0.  A single-function
// build declares the callee extern and spills pFree to s0 (27 words off).
// This source contains both functions; tu_build_function.py compiles them as
// one translation unit, renames the static callee's input section and places
// it at 0x36ffb0 so the jal encoding also matches.  The branch layout needs
// the positive form:
//
//   if (pFree[0x35] != 0) {
//       if ((pFree[0x31] & 2) != 0 || pEm->m739 != 0) { ... return 1; }
//   }
//   return 0;
//
// The early-return form with `== 0` emits the inverted bnez layout (22 words
// off).  pFree must be unsigned char* (lbu, not lb).  Verified byte-exact via
// the TU build wrapper.

class classPLAYER {
};

class classEMNPC_EX {
public:
    char pad0[0x16];
    unsigned char m16;
    unsigned char m17;
    char pad1[0x4cd - 0x18];
    signed char m4cd;
    char pad2[0x514 - 0x4ce];
    classPLAYER *m514;
    char pad3[0x739 - 0x518];
    unsigned char m739;
    char pad4[0x9a0 - 0x73a];
    char m9a0[0x60];
};

static void em2e_set_action(classEMNPC_EX *p, unsigned char action)
{
    char *q = p->m9a0;
    if (action == 39) {
        action = 39;
    }
    if (*(unsigned char *)(q + 0x28) != 1) {
        *(unsigned char *)(q + 0x29) = action;
    }
    else {
        *(unsigned char *)(q + 0x29) = p->m16;
    }
    *(unsigned char *)(q + 0x28) = 1;
    if (p->m4cd < 0) {
        p->m4cd = 1;
    }
    *(unsigned char *)(q + 0x3a) = 0;
    *(unsigned char *)(q + 0x2a) = 0;
    *(unsigned char *)(q + 0x2b) = 0;
    p->m16 = action;
    p->m17 = 0;
    p->m739 = 0;
}

unsigned char em2e_area_search_ck(classEMNPC_EX *pEm)
{
    unsigned char *pFree = (unsigned char *)pEm->m9a0;
    classPLAYER *pPl = (classPLAYER *)*(int *)0x4e6e60;
    if (pFree[0x35] != 0) {
        if ((pFree[0x31] & 2) != 0 || pEm->m739 != 0) {
            pEm->m514 = pPl;
            pFree[0x24] = 1;
            em2e_set_action(pEm, 0x25);
            pFree[0x32] = 0;
            pFree[0x35] = 0;
            pFree[0x31] = 0;
            return 1;
        }
    }
    return 0;
}
