// Recovered from em31.cpp: em31_combi_think at 0x3a4110, 432 bytes.
// choose combination attack

// Recovered from em31.cpp: em31_combi_think at 0x3a4110, 432 bytes.
// Picks the combination attack for the current combi step: it confirms the
// step against the partner's work and chooses the action (by gladiator id
// for steps 5 and 6).  Returns 1 when an action was chosen.
// Jump table: --rodata 0x4aec70.

#ifndef RECOVERED_EM31_COMBI_THINK_CPP
#define RECOVERED_EM31_COMBI_THINK_CPP

struct EM31_FREE {
    char pad0[13];
    unsigned char m13;
    unsigned char m14;
};

struct GAME_STATE {
    char pad0[9];
    unsigned char m9;
    unsigned char m10;
    char pad1[1];
    unsigned char m12;
    unsigned char m13;
    unsigned char m14;
    char pad2[1];
    float m10f;
    char pad3[0x1c - 0x14];
    char *m1c;
};

class classEMNPC_CORE {
public:
    char pad0[2];
    unsigned char mId;
};

extern GAME_STATE *DAT_004b1f4c __attribute__((section(".sdata")));

int em31_combi_think(classEMNPC_CORE *pEm)
{
    EM31_FREE *pBfw = (EM31_FREE *)(DAT_004b1f4c->m1c + 2464);

    switch (DAT_004b1f4c->m12) {
    case 1:
        DAT_004b1f4c->m13 = DAT_004b1f4c->m12;
        if (pBfw->m13 == 1)
            DAT_004b1f4c->m9 = 40;
        else
            DAT_004b1f4c->m9 = 0;
        return 1;
    case 2:
        DAT_004b1f4c->m13 = DAT_004b1f4c->m12;
        if (pBfw->m13 == 2)
            DAT_004b1f4c->m9 = 41;
        else
            DAT_004b1f4c->m9 = 0;
        return 1;
    case 3:
        if (DAT_004b1f4c->m10f < 600.0f) {
            DAT_004b1f4c->m9 = 35;
            return 1;
        }
        break;
    case 4:
        DAT_004b1f4c->m9 = 36;
        return 1;
    case 5:
        DAT_004b1f4c->m13 = DAT_004b1f4c->m12;
        if (pBfw->m13 == 5)
            DAT_004b1f4c->m9 = (pEm->mId == 49) ? 33 : 34;
        else
            DAT_004b1f4c->m9 = 0;
        return 1;
    case 6:
        DAT_004b1f4c->m13 = DAT_004b1f4c->m12;
        if (pBfw->m13 == 6)
            DAT_004b1f4c->m9 = (pEm->mId == 49) ? 42 : 38;
        else
            DAT_004b1f4c->m9 = 0;
        return 1;
    case 7:
        if (DAT_004b1f4c->m10 == 1) {
            DAT_004b1f4c->m9 = 52;
            pBfw->m14 = 0;
            DAT_004b1f4c->m14 = 0;
            return 1;
        }
        break;
    case 0:
        DAT_004b1f4c->m13 = 0;
        break;
    }
    return 0;
}

#endif
