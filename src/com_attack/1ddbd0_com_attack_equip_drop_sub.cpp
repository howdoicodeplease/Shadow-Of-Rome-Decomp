// Recovered from com_attack.cpp: com_attack_equip_drop_sub at 0x1ddbd0, 472 bytes.
// ascending switch

// Recovered from com_attack.cpp: com_attack_equip_drop_sub at 0x1ddbd0, 472 bytes.
// Drops a weapon: plays the drop sound (player 0x2000600, extra sounds for
// weapon ids 14 and 40; others 0x20000600), then for the four breakable ids
// spawns the broken-weapon model at the weapon's position facing the
// character and sets the weapon status to 13; any other weapon gets status 4.
// The switch cases are listed ascending so 3.0 emits retail's 207..194 chain.

#ifndef RECOVERED_COM_ATTACK_EQUIP_DROP_SUB_CPP
#define RECOVERED_COM_ATTACK_EQUIP_DROP_SUB_CPP

#include "include/vu0.h"

class classWORK_MAN;

class classOBJ_MODEL {
public:
    unsigned char _pad_0[24];
    unsigned char m18; // +0x18
    unsigned char _pad_19[935];
    float m3c0[4] __attribute__((aligned(16))); // +0x3c0
    short m3d0; // +0x3d0
    short m3d2; // +0x3d2
    short m3d4; // +0x3d4
};

class classCHARACTER {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup; // +0x1
    unsigned char _pad_2[176];
    short mb2; // +0xb2
};

class classWEAPON {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup; // +0x1
    unsigned char mId; // +0x2
    unsigned char _pad_3[141];
    float mPos[4] __attribute__((aligned(16))); // +0x90
};

extern char DAT_004e69e0[];

extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" void status_set(classWEAPON *, int);
extern "C" classOBJ_MODEL *malloc(classWORK_MAN *, unsigned int, unsigned int, unsigned int, unsigned int);

void com_attack_equip_drop_sub(classCHARACTER *pCom, classWEAPON *pWep)
{
    int no = -1;

    if (pWep != 0) {
        if (pCom->mGroup == 0) {
            se_call_setid_com(0x2000600, (unsigned int)pWep, pWep->mGroup, pWep->mId, pWep->mPos, 0, 0, 0);
            if (pWep->mId == 14)
                se_call_setid_com(0x13000600, (unsigned int)pWep, pWep->mGroup, 15, pWep->mPos, 0, 0, 0);
            if (pWep->mId == 40)
                se_call_setid_com(0x13000600, (unsigned int)pWep, pWep->mGroup, 24, pWep->mPos, 0, 0, 0);
        } else {
            se_call_setid_com(0x20000600, (unsigned int)pWep, pWep->mGroup, pWep->mId, pWep->mPos, 0, 0, 0);
        }
        switch (pWep->mId) {
        case 194: no = 135; break;
        case 195: no = 134; break;
        case 196: no = 144; break;
        case 207: no = 164; break;
        }
        if (no < 0) {
            status_set(pWep, 4);
        } else {
            classOBJ_MODEL *pObj = malloc((classWORK_MAN *)DAT_004e69e0, 4, no, 0, 0);
            if (pObj != 0) {
                sceVu0CopyVector(pObj->m3c0, pWep->mPos);
                pObj->m3d0 = 0;
                pObj->m3d2 = pCom->mb2;
                pObj->m3d4 = 0;
                pObj->m18 = 4;
            }
            status_set(pWep, 13);
        }
    }
}

#endif
