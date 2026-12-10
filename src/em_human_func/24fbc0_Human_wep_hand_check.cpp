// Recovered from em_human_func.cpp: Human_wep_hand_check at 0x24fbc0, 264 bytes.
// switch cases 1,2,3 with early returns

// Recovered from em_human_func.cpp: Human_wep_hand_check at 0x24fbc0, 264 bytes.
// Which hands hold usable weapons: bit 0 for the right hand (+0x524 held,
// +0x51c empty), bit 1 for the left (+0x520 empty, +0x528 held). Returns 5
// for a special right-hand case, 4 for a two-handed right weapon, 3 both,
// 2 left, 1 right, 0 none (and clears the +0x70f request).

#ifndef RECOVERED_HUMAN_WEP_HAND_CHECK_CPP
#define RECOVERED_HUMAN_WEP_HAND_CHECK_CPP

class classWEAPON {
public:
    char pad0[0x4e8];
    unsigned long long m4e8;
};
class classEMNPC_EX {
public:
    char pad0[0x382];
    short m382;
    char pad1[0x4cc - 0x384];
    signed char m4cc;
    char pad2[0x51c - 0x4cd];
    classWEAPON *m51c;
    classWEAPON *m520;
    classWEAPON *m524;
    classWEAPON *m528;
};
class classEM_CONTROLLER {
public:
    char pad0[0x70f];
    signed char m70f;
    char pad1[0x812 - 0x710];
    signed char m812;
};

int Human_wep_hand_check(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    unsigned int hand = 0;
    if (pCtrl->m70f != 0) {
        pCtrl->m70f = 0;
        return 0;
    }
    if (pEm->m382 < 0) {
        return 0;
    }
    if (pEm->m524 != 0) {
        if (pCtrl->m812 != 0 && pEm->m4cc != 0) {
            return 5;
        }
        if (pEm->m51c == 0) {
            hand |= 1;
        }
    }
    if (pEm->m520 == 0 && pEm->m528 != 0) {
        hand |= 2;
    }
    if (hand == 0) {
        return 0;
    }
    switch (hand) {
    case 1:
        if ((pEm->m524->m4e8 & 3) == 3) {
            return 4;
        }
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    }
    return 0;
}

#endif
