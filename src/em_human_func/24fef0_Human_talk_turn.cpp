// Recovered from em_human_func.cpp: Human_talk_turn at 0x24fef0, 304 bytes.
// group1 clean C

#ifndef RECOVERED_HUMAN_TALK_TURN_CPP
#define RECOVERED_HUMAN_TALK_TURN_CPP

// Recovered from em_human_func.cpp: Human_talk_turn at 0x24fef0, 304 bytes.
// Step 0 plays motion 0 (unless +0x710 bit 31); then the player and the
// NPC turn toward each other by 0x60 a frame (the NPC stays put when
// +0x710 bit 30 is set). When both are facing, +0x16 advances.

class classPLAYER {
public:
    char pad0[0x90];
    float mPos_x;           // +0x90
    char pad94[4];
    float mPos_z;           // +0x98
    char pad9c[0xb2 - 0x9c];
    short mDir;             // +0xb2
};

class classEMNPC_EX {
public:
    char pad0[0x16];
    unsigned char m16;
    unsigned char m17;
    char pad18[0x90 - 0x18];
    float mPos_x;           // +0x90
    char pad94[4];
    float mPos_z;           // +0x98
    char pad9c[0xb2 - 0x9c];
    short mDir;             // +0xb2
    char padb4[0x710 - 0xb4];
    unsigned int m710;
};

extern classPLAYER *DAT_004e6e60;
extern "C" void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);
short Dir_get(float, float, float, float);
short Dir_move(short *, short, short);

void Human_talk_turn(classEMNPC_EX *pEm)
{
    classPLAYER *pPl = DAT_004e6e60;
    short pl_dir;
    short em_dir;
    int pl_rest;
    short em_rest;

    switch (pEm->m17) {
    case 0:
        if ((pEm->m710 & 0x80000000) == 0) {
            Human_motion_set(pEm, 0, 10, 16);
        }
        pEm->m17++;
    case 1:
        pl_dir = Dir_get(pPl->mPos_x, pPl->mPos_z, pEm->mPos_x, pEm->mPos_z);
        em_dir = Dir_get(pEm->mPos_x, pEm->mPos_z, pPl->mPos_x, pPl->mPos_z);
        pl_rest = Dir_move(&pPl->mDir, pl_dir, 0x60);
        em_rest = (pEm->m710 & 0x40000000) ? 0 : Dir_move(&pEm->mDir, em_dir, 0x60);
        if (!pl_rest && !em_rest) {
            pEm->m16++;
            pEm->m17 = 0;
        }
        break;
    }
}

#endif
