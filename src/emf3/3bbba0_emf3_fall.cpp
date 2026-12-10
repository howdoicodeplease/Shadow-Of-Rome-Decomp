// emf3_fall  0x3bbba0  (384 B)  from emf3.cpp
// Two-stage fall reaction.  State 0 sets free+0x14 = 6, then tests bit 0x14 of
// the 64-bit word at +0x38 (mask 0x1400000000).  When clear it calls
// Human_damage_set_prepare(pEm), com_damage_init(pEm,9,1,0,6,0) and m17 = 0.
// When set it takes motion_no_get(m21c,0), and for motion numbers 117/134/133/
// 143 calls com_damage_init(pEm,10,1,0,6,0), otherwise (10,0,0,6,0), then
// m17 = 1.  It increments m16 and falls into state 1: com_damage_move(pEm);
// if that returns 0 it exits, otherwise m17 == 0 runs damage_quit(pEm,1), and
// m17 != 0 sets +0x71e = 5 and runs die_start(pEm,1).
//
// Two source shapes are load-bearing:
//  - the mask test is written inverted, `if (!(m38 & mask)) { clear path }
//    else { set path }`, so MWCC branches to the set path and lays the clear
//    path inline, matching retail's bnez at 3bbbe8.
//  - the four motion cases are listed 143, 133, 134, 117; MWCC reverses the
//    comparison order and emits retail's 117, 134, 133, 143 chain.  Listing
//    them 117, 134, 133, 143 is four words off.
// State 0 has no break: the m16++ falls directly into state 1.  Verified
// byte-exact.

class classEMNPC_EX {
public:
    char pad16[0x16];
    unsigned char m16;
    unsigned char m17;
    char pad38[0x38 - 0x18];
    unsigned long m38;
    char pad21c[0x21c - 0x40];
    void *m21c;
    char pad71e[0x71e - 0x220];
    unsigned char m71e;
    char pad9a0[0x9a0 - 0x71f];
};

extern "C" void Human_damage_set_prepare(void *);
extern "C" void com_damage_init(void *, int, int, int, int, int);
extern "C" int motion_no_get(void *, unsigned int);
extern "C" int com_damage_move(void *);
extern "C" void damage_quit(void *, int);
extern "C" void die_start(void *, int);

void emf3_fall(classEMNPC_EX *pEm)
{
    char *pFree = (char *)pEm + 0x9a0;
    switch (pEm->m16) {
    case 0:
        pFree[0x14] = 6;
        if (!(pEm->m38 & 0x1400000000UL)) {
            Human_damage_set_prepare(pEm);
            com_damage_init(pEm, 9, 1, 0, 6, 0);
            pEm->m17 = 0;
        }
        else {
            unsigned char mot = (unsigned char)motion_no_get(pEm->m21c, 0);
            switch (mot) {
            case 143:
            case 133:
            case 134:
            case 117:
                com_damage_init(pEm, 10, 1, 0, 6, 0);
                break;
            default:
                com_damage_init(pEm, 10, 0, 0, 6, 0);
                break;
            }
            pEm->m17 = 1;
        }
        pEm->m16++;
    case 1:
        if (com_damage_move(pEm) == 0)
            break;
        if (pEm->m17 == 0) {
            damage_quit(pEm, 1);
        }
        else {
            pEm->m71e = 5;
            die_start(pEm, 1);
        }
        break;
    }
}
