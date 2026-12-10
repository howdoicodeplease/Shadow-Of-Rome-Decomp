class EMF3_WORK {
public:
    char pad[0x14];
    unsigned char f14;
    unsigned char f15;
    signed char f16;
};

class classEMNPC_EX {
public:
    char pad0[0x16];
    unsigned char s16;
    unsigned char s17;
    char pad1[0x739 - 0x18];
    unsigned char s739;
};

void emf3_battle_burn(classEMNPC_EX* pEm)
{
    bool bVar1;
    if ((*(unsigned long *)((char*)pEm + 0x20) & 0x20000000000UL) == 0) {
        if (*(int *)((char*)pEm + 0x51c) != 0) {
            *(int *)((char*)pEm + 0x738) = 0x101;
            bVar1 = true;
        }
        else {
            *(int *)((char*)pEm + 0x738) = 0x102;
            bVar1 = true;
        }
    }
    else {
        bVar1 = false;
    }
    if (!bVar1 && pEm->s739 != 0) {
        EMF3_WORK* w = (EMF3_WORK *)((char*)pEm + 0x9a0);
        if (w->f14 != 1) {
            w->f15 = 0x34;
        }
        else {
            w->f15 = pEm->s16;
        }
        w->f14 = 1;
        pEm->s16 = 0x34;
        pEm->s17 = 0;
        pEm->s739 = 0;
    }
    return;
}
