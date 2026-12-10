// emfa_wep_type_ck  0x401390  (120 B)  from emfa.cpp
// Classifies the NPC's equipped weapon from the right-hand WEP at pEm+0x51c
// (falling back to the left-hand WEP at +0x520).  The 64-bit flag word at
// WEP+0x4e8 bit 50 selects 3, bit 51 selects 4, otherwise 2; with no right-hand
// weapon a present left-hand weapon returns 1 and nothing returns 0.
//
// The masks are **4UL << 48 / 8UL << 48** (0x4000000000000 / 0x8000000000000),
// not 0x4/0x8 << 32: retail builds them with `lui 0x4; dsll32 v0,v0,0`, i.e.
// 0x40000 << 32.  Getting the shift wrong produces the right control flow but
// seven differing words (constant materialisation and the result mask).
// Verified byte-exact.

struct WEP {
    char pad[0x4e8];
    unsigned long m4e8;
};

class classEMNPC_EX {
public:
    char pad51c[0x51c];
    WEP *m51c;
    WEP *m520;
};

unsigned char emfa_wep_type_ck(classEMNPC_EX *pEm);

unsigned char emfa_wep_type_ck(classEMNPC_EX *pEm)
{
    WEP *pWep_rh = pEm->m51c;
    WEP *pWep_lh = pEm->m520;
    unsigned char result;
    if (pWep_rh != 0) {
        if ((pWep_rh->m4e8 & (4UL << 48)) != 0)
            result = 3;
        else if ((pWep_rh->m4e8 & (8UL << 48)) != 0)
            result = 4;
        else
            result = 2;
    }
    else if (pWep_lh != 0)
        result = 1;
    else
        result = 0;
    return result;
}
