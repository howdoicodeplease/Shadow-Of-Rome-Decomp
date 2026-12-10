// Recovered from pl_common.cpp: Pl_attack_ck_cmd_sitatuki at 0x15df60, 424 bytes.
// Fable clean C

#ifndef RECOVERED_PL_ATTACK_CK_CMD_SITATUKI_CPP
#define RECOVERED_PL_ATTACK_CK_CMD_SITATUKI_CPP

class classMOTION_SPLINE {
public:
    unsigned int seq_get(unsigned int);
};

class classCHARACTER {
public:
    unsigned char mFlag0;
    char pad1[0x90 - 1];
    float mPos[4];
    char padA0[0x214 - 0xa0];
    int m214;
    char pad218[0x21c - 0x218];
    classMOTION_SPLINE *mpMotion;
    char pad220[0x382 - 0x220];
    short m382;
    char pad384[0x448 - 0x384];
    unsigned long m448;
};

class classPLAYER : public classCHARACTER {
public:
    char pad450[0x4ca - 0x450];
    signed char m4ca;
    char pad4cb[0x514 - 0x4cb];
    classCHARACTER *mp514;
    char pad518[0x6dc - 0x518];
    classCHARACTER *mp6dc;
    classCHARACTER *mp6e0;
    char pad6e4[0x7f4 - 0x6e4];
    unsigned int m7f4;
};

float Vu0_distance(float *, float *);
void Pl_attack_param_set(classPLAYER *, unsigned int, unsigned int);

static inline classCHARACTER *tgt_get(classPLAYER *pPl)
{
    classCHARACTER *p;
    if ((p = pPl->mp6e0) != 0)
        return p;
    if ((p = pPl->mp6dc) != 0)
        return p;
    return 0;
}

static inline int tgt_get(classPLAYER *pPl, classCHARACTER **pp)
{
    if ((*pp = pPl->mp6e0) != 0)
        return 1;
    if ((*pp = pPl->mp6dc) != 0)
        return 1;
    return 0;
}

unsigned int Pl_attack_ck_cmd_sitatuki(classPLAYER *pPl)
{
    classCHARACTER *pChar;
    float rad;

    if (pPl->mp6e0) {
        pChar = pPl->mp6e0;
    } else if (pPl->mp6dc) {
        pChar = pPl->mp6dc;
    } else {
        return 0;
    }
    if (!(pPl->m7f4 & 0x20000))
        return 0;
    if (pPl->m4ca)
        return 0;
    if (!(pChar->mFlag0 & 4) || (pChar->mFlag0 & 8))
        return 0;
    if (pChar->m382 < 0)
        return 0;
    if (!pChar->m214)
        return 0;
    if (!(pChar->mpMotion->seq_get(0) & 0x80000))
        return 0;
    switch (pChar->m448 & 7) {
    case 0:
    case 3:
        rad = 160.0f;
        break;
    case 1:
        rad = 180.0f;
        break;
    case 2:
        rad = 200.0f;
        break;
    }
    if (!(Vu0_distance(pPl->mPos, pChar->mPos) <= rad))
        return 0;
    Pl_attack_param_set(pPl, 4, 17);
    pPl->mp514 = pChar;
    return 1;
}

#endif
