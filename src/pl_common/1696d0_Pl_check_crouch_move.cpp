// Recovered from pl_common.cpp: Pl_check_crouch_move at 0x1696d0, 584 bytes.

#ifndef RECOVERED_PL_CHECK_CROUCH_MOVE_CPP
#define RECOVERED_PL_CHECK_CROUCH_MOVE_CPP

class classCHARACTER {
public:
    char pad0[0x4e8];
    unsigned long m4e8;
};
class classPLAYER {
public:
    char pad0[2];
    unsigned char m2;
    char pad1[0x14 - 3];
    union {
        unsigned int i;
        unsigned char b[4];
    } m14;
    char pad2[0x20 - 0x18];
    unsigned long m20;
    char pad3[0x448 - 0x28];
    unsigned long m448;
    char pad4[0x51c - 0x450];
    classCHARACTER *m51c;
    classCHARACTER *m520;
    char pad5[0x6d0 - 0x524];
    short m6d0;
    char pad6[0x7ec - 0x6d2];
    unsigned int m7ec;
    char pad7[0x7f4 - 0x7f0];
    unsigned int m7f4;
};

unsigned int Pl00_attack_ck(classPLAYER *pPl, unsigned int mode);
unsigned int Pl03_attack_ck(classPLAYER *pPl, unsigned int mode);
unsigned int Pl10_attack_ck(classPLAYER *pPl, unsigned int mode);
unsigned char Check_Round_Item_Num(void);

static inline unsigned int pl_attack_ck(classPLAYER *pPl)
{
    switch (pPl->m2) {
    case 0:
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
        return Pl00_attack_ck(pPl, 0);
    case 3:
    case 10:
        return Pl03_attack_ck(pPl, 0);
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
        return Pl10_attack_ck(pPl, 0);
    }
    return 0;
}

static inline int round_item_ck(classPLAYER *pPl)
{
    if ((pPl->m7f4 & 0x200000) && Check_Round_Item_Num()) return 1;
    return 0;
}

static inline int crouch_ck(classPLAYER *pPl)
{
    classCHARACTER *pL = pPl->m51c;
    classCHARACTER *pR = pPl->m520;

    if (pPl->m448 & 0xc0) return 0;
    if ((pPl->m7ec & 0x1000000) && (!pL || (pL->m4e8 & 0x400000000ULL) || (pR && (pR->m4e8 & 0x20000000)))) return 1;
    return 0;
}

unsigned int Pl_check_crouch_move(classPLAYER *pPl)
{
    if (pPl->m6d0 == 0) {
        if (pl_attack_ck(pPl)) return 1;
        pPl->m20 |= 0x8000000000000ULL;
        if (round_item_ck(pPl)) {
            pPl->m14.i = pPl->m14.b[0] + 0x2100;
            return 1;
        }
        if (crouch_ck(pPl)) {
            pPl->m14.i = pPl->m14.b[0] + 0x1b00;
            return 1;
        }
    }
    return 0;
}

#endif
