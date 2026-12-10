// Recovered from pl_common.cpp: Pl_check_attack at 0x166850, 376 bytes.
// exact; Pl_attack_ck inlined

#ifndef RECOVERED_PL_CHECK_ATTACK_CPP
#define RECOVERED_PL_CHECK_ATTACK_CPP

// Pl_check_attack (0x166850): Pl_attack_ck(pPl, 6) inlined, then the
// common cancel check.

class classPLAYER {
public:
    char pad0[2];
    unsigned char mId;
    char pad3[0x624 - 3];
    signed char m624;
};

unsigned int Pl00_attack_ck(classPLAYER *, unsigned int);
unsigned int Pl03_attack_ck(classPLAYER *, unsigned int);
unsigned int Pl10_attack_ck(classPLAYER *, unsigned int);
int Pl_check_cancel_common(classPLAYER *, int);
int Pl_wait_param_set(classPLAYER *, int);

inline unsigned int Pl_attack_ck(classPLAYER *pPl, unsigned int type)
{
    unsigned int ret;
    switch (pPl->mId) {
    case 0:
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
        ret = Pl00_attack_ck(pPl, type);
        break;
    case 3:
    case 10:
        ret = Pl03_attack_ck(pPl, type);
        break;
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
        ret = Pl10_attack_ck(pPl, type);
        break;
    default:
        ret = 0;
        break;
    }
    return ret;
}

unsigned int Pl_check_attack(classPLAYER *pPl)
{
    int flag;

    if (!pPl->m624)
        return 0;
    if (Pl_attack_ck(pPl, 6))
        return 1;
    flag = Pl_check_cancel_common(pPl, 1);
    if (flag) {
        if (flag > 0)
            Pl_wait_param_set(pPl, 0);
        return 1;
    }
    return 0;
}

#endif
