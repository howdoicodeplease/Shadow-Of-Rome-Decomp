// Recovered from pl_common.cpp: Pl_attack_ck_cmd_normal at 0x15e2e0, 780 bytes.

#ifndef RECOVERED_PL_ATTACK_CK_CMD_NORMAL_CPP
#define RECOVERED_PL_ATTACK_CK_CMD_NORMAL_CPP

class classCHARACTER {
public:
    char pad0[0x4e8];
    unsigned long m4e8;
};
class classPLAYER {
public:
    char pad0[0x14];
    union {
        unsigned int i;
        unsigned char b[4];
    } m14;
    char pad1[0x28 - 0x18];
    unsigned long m28;
    char pad2[0x4cc - 0x30];
    signed char m4cc;
    char pad3[0x51c - 0x4cd];
    classCHARACTER *m51c;
    classCHARACTER *m520;
    int m524;
    int m528;
    char pad4[0x5d8 - 0x52c];
    unsigned char m5d8;
    char pad5[0x7f4 - 0x5d9];
    unsigned int m7f4;
};

void Pl_attack_param_set(classPLAYER *pPl, unsigned int kind, unsigned int prm);

static inline void attack_set(classPLAYER *pPl, int mode, unsigned int kind, unsigned int prm)
{
    if (pPl->m5d8 == 0) {
        if (mode == 0) {
            pPl->m14.i = pPl->m14.b[0] + 0x1002b00;
        }
        Pl_attack_param_set(pPl, kind, prm | 0x100);
    } else {
        Pl_attack_param_set(pPl, kind, prm);
    }
}

unsigned int Pl_attack_ck_cmd_normal(classPLAYER *pPl, int mode)
{
    classCHARACTER *pL;
    classCHARACTER *pR;
    unsigned int a, b, c;

    pL = pPl->m51c;
    pR = pPl->m520;

    if (mode == 0) {
        a = 17;
        b = 33;
        c = 34;
    } else {
        a = 273;
        b = 289;
        c = 290;
    }
    if (pPl->m7f4 & 0x20000) {
        if (mode && ((pPl->m28 & 0x2000000000000UL) || pPl->m524)) return 0;
        if (pL == 0 || (pL->m4e8 & 0x1000000)) {
            Pl_attack_param_set(pPl, 0, a);
            return 1;
        }
        if (pL->m4e8 & 0x8000) {
            attack_set(pPl, mode, 7, a);
            return 1;
        }
    }
    if ((pPl->m7f4 & 0x40000) && pPl->m4cc >= 0) {
        if (mode && ((pPl->m28 & 0x2000000000000UL) || pPl->m528)) return 0;
        if (pL && (pL->m4e8 & 2)) {
            if (pL->m4e8 & 0x1000000) {
                Pl_attack_param_set(pPl, 1, b);
                return 1;
            }
            if (pL->m4e8 & 0x8000) {
                attack_set(pPl, mode, 7, a);
                return 1;
            }
        }
        if (pR == 0 || (pR->m4e8 & 0x1000000)) {
            Pl_attack_param_set(pPl, 1, c);
            return 2;
        }
        if (pR && (pR->m4e8 & 0x8000)) {
            attack_set(pPl, mode, 8, c);
            return 2;
        }
    }
    if ((pPl->m7f4 & 0x80000) && pL && (pL->m4e8 & 0x8000)) {
        attack_set(pPl, mode, 7, a);
        return 1;
    }
    return 0;
}

#endif
