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
    char pad2[0x9a0 - 0x73a];
    EMF3_WORK work;
};

unsigned char emf3_damage_ck(classEMNPC_EX* pEm)
{
    EMF3_WORK* w = &pEm->work;
    if (w->f16 == 1) {
        if (w->f14 != 1) {
            w->f15 = 0x32;
        }
        else {
            w->f15 = pEm->s16;
        }
        w->f14 = 1;
        pEm->s16 = 0x32;
        pEm->s17 = 0;
        pEm->s739 = 0;
        w->f16 = 0;
        return 1;
    }
    w->f16 = 0;
    return 0;
}
