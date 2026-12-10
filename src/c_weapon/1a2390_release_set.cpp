// Recovered from c_weapon.cpp: release_set at 0x1a2390, 328 bytes.

// release_set at 0x1a2390, 328 bytes.

#ifndef RECOVERED_RELEASE_SET_CPP
#define RECOVERED_RELEASE_SET_CPP

#include "include/vu0.h"

class classITEM_DISP;

class classCHARACTER {
public:
    unsigned char _pad_0[0x4e3];
    unsigned char m4e3;   // +0x4e3
    unsigned char m4e4;   // +0x4e4
    unsigned char m4e5;   // +0x4e5
    unsigned char m4e6;   // +0x4e6
};

class classOBJ_MODEL {
public:
    unsigned char m00;    // +0x00
    unsigned char m01;    // +0x01
    unsigned char _pad_2[0x51c - 2];
    unsigned int m51c[4]; // +0x51c
};

class classWEAPON {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR m90;    // +0x90
    sceVu0FVECTOR mA0;    // +0xa0
    unsigned char _pad_b0[0x384 - 0xb0];
    unsigned int m384;    // +0x384
    unsigned char _pad_388[0x395 - 0x388];
    signed char m395;     // +0x395

    void release_set(classOBJ_MODEL * pObj, unsigned char flag);
};

extern int DAT_004ff610 __attribute__((section(".data")));

extern "C" void get_item(classITEM_DISP *, unsigned int, unsigned int);
extern "C" int Wep_motion_id_search(classCHARACTER *, int);
extern "C" void com_wep_motion_set(classCHARACTER *);

void classWEAPON::release_set(classOBJ_MODEL * pObj, unsigned char flag)
{
    if (m395 < 0) {
        return;
    }
    if ((unsigned int)this != pObj->m51c[m395]) {
        return;
    }

    if (pObj->m01 == 0) {
        unsigned int equip_flag;
        if (flag) {
            equip_flag = 0x40000000;
        } else {
            equip_flag = 0x80000000;
        }
        get_item((classITEM_DISP *)&DAT_004ff610,
                 *(unsigned char *)(pObj->m51c[m395] + 2) | equip_flag,
                 pObj->m51c[m395]);
    }
    pObj->m51c[m395] = 0;

    if (m395 == 0 || m395 == 1) {
        classCHARACTER * pChr = (classCHARACTER *)m384;
        int motion = Wep_motion_id_search(pChr, -1);

        if (m395 == 0) {
            pChr->m4e3 = (unsigned char)motion;
        } else if (m395 == 1) {
            pChr->m4e4 = (unsigned char)motion;
        } else if (m395 == 2) {
            pChr->m4e5 = (unsigned char)motion;
        } else if (m395 == 3) {
            pChr->m4e6 = (unsigned char)motion;
        }
        com_wep_motion_set((classCHARACTER *)pObj);
    }

    sceVu0CopyVector(m90, mA0);
}

#endif
