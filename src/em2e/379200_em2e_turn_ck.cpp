// em2e_turn_ck  0x379200  (172 B)  from em2e.cpp
// classEMNPC turn check.  Requires either bit 0 of pFree+0x31 or pEm->m739,
// then a non-null pEm->m514.  State 1 accepts bit 1 of pFree+0x2f; state 2
// accepts bit 5 (0x20); either match calls em2e_set_action(pEm, 6) and
// returns 1.  Everything else returns 0.
//
// The positive nested form is required:
//
//   if ((pFree[0x31] & 1) != 0 || pEm->m739 != 0) {
//       if (pEm->m514 != 0) { ... }
//   }
//   return 0;
//
// The early-return form with `== 0` is 34 words off.  pFree must be
// unsigned char* so the state/flag loads are lbu.  Verified byte-exact.

class classEMNPC_EX {
public:
    char pad0[0x514];
    unsigned int m514;
    char pad1[0x739 - 0x518];
    unsigned char m739;
    char pad2[0x9a0 - 0x73a];
    char m9a0[0x40];
};

void em2e_set_action(classEMNPC_EX *, unsigned char);

unsigned char em2e_turn_ck(classEMNPC_EX *pEm)
{
    unsigned char *pFree = (unsigned char *)pEm->m9a0;
    if ((pFree[0x31] & 1) != 0 || pEm->m739 != 0) {
        if (pEm->m514 != 0) {
            if (pFree[0x24] == 1) {
                if ((pFree[0x2f] & 2) != 0) {
                    em2e_set_action(pEm, 6);
                    return 1;
                }
            }
            else if (pFree[0x24] == 2) {
                if ((pFree[0x2f] & 0x20) != 0) {
                    em2e_set_action(pEm, 6);
                    return 1;
                }
            }
        }
    }
    return 0;
}
