// Recovered from pl_common.cpp: Pl_check_equip_hand at 0x166ee0, 284 bytes.
// Pl_check_equip_hand matched (group2)

#ifndef RECOVERED_PL_CHECK_EQUIP_HAND_CPP
#define RECOVERED_PL_CHECK_EQUIP_HAND_CPP

// Pl_check_equip_hand at 0x166ee0 (pl_common.cpp).

class classPLAYER {
public:
    unsigned char _pad_0[2];
    unsigned char mId;             // +0x2
    unsigned char _pad_3[0x624 - 3];
    signed char m624;              // +0x624
};

extern "C" unsigned int Pl00_attack_ck(classPLAYER *, unsigned int);
extern "C" unsigned int Pl03_attack_ck(classPLAYER *, unsigned int);
extern "C" unsigned int Pl10_attack_ck(classPLAYER *, unsigned int);

static inline unsigned int Pl_attack_ck(classPLAYER * pPl, unsigned int mode)
{
    switch (pPl->mId) {
    case 0:
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
        return Pl00_attack_ck(pPl, mode);
    case 3:
    case 10:
        return Pl03_attack_ck(pPl, mode);
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
        return Pl10_attack_ck(pPl, mode);
    }
    return 0;
}

unsigned int Pl_check_equip_hand(classPLAYER * pPl)
{
    if (pPl->m624 == 3 && Pl_attack_ck(pPl, 0)) {
        return 1;
    }
    return 0;
}

#endif
