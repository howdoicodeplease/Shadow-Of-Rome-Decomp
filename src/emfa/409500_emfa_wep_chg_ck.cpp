#ifndef RECOVERED_EMFA_WEP_CHG_CK_CPP
#define RECOVERED_EMFA_WEP_CHG_CK_CPP

// Recovered from emfa.cpp: emfa_wep_chg_ck at 0x409500, 264 bytes.
// Advances PAD-like weapon change state held in mEmnpc_free[0x19] (pFree+0x19)
// from the low two bits of the 64-bit weapon word at +0x4e8:
//   state 0: bits==1 -> state 1; bits==3 -> state 2 (no change otherwise)
//   state 1: bits==3 -> state 2; no weapon -> state 0 (result 1 either way)
//   state 2: bits==1 -> state 1; no weapon -> state 0
// result is 0 unless a transition happened.  pWep is pEm->mpWep (+0x51c).
//
// The outer dispatch must be a switch listing cases 0, 1, 2: MWCC then probes
// 2, 1, 0 and places the case bodies ascending, which is retail's layout (an
// if-chain probes in the same order but keeps every body inline and loses
// 40 bytes).  The state-0 and state-2 inner tests are single/multi-case
// switches as well (probe-descending, body-ascending); the state-1 test stays
// an if because a switch there grows the function to 280 bytes.  EMFA_FREE
// must be declared before pWep so pFree lands in t0 and pWep in a3.

struct EMFA_FREE {
    char pad0[0x19];
    unsigned char m19;
};

class classWEAPON {
public:
    char pad0[0x4e8];
    unsigned long m4e8;
};

class classEMNPC_EX {
public:
    char pad0[0x51c];
    classWEAPON *mpWep;
    char pad1[0x9a0 - 0x520];
    unsigned char mEmnpc_free[96];
};

unsigned char emfa_wep_chg_ck(classEMNPC_EX *pEm)
{
    EMFA_FREE *pFree = (EMFA_FREE *)((char *)pEm + 0x9a0);
    classWEAPON *pWep = pEm->mpWep;
    unsigned char result = 0;
    switch (pFree->m19) {
    case 0:
        if (pWep != 0) {
            switch (pWep->m4e8 & 3) {
            case 1:
                pFree->m19 = 1;
                result = 1;
                break;
            case 3:
                pFree->m19 = 2;
                result = 1;
                break;
            }
        }
        break;
    case 1:
        if (pWep != 0) {
            if ((pWep->m4e8 & 3) == 3) {
                pFree->m19 = 2;
                result = 1;
            }
        } else {
            pFree->m19 = 0;
            result = 1;
        }
        break;
    case 2:
        if (pWep != 0) {
            switch (pWep->m4e8 & 3) {
            case 1:
                pFree->m19 = 1;
                result = 1;
                break;
            }
        } else {
            pFree->m19 = 0;
            result = 1;
        }
        break;
    }
    return result;
}

#endif
