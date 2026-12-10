// Recovered from wep_opt.cpp: Wp40_prog at 0x26de10, 488 bytes.
// Wp40 prog

// Recovered from wep_opt.cpp: Wp40_prog at 0x26de10, 488 bytes.
// Weapon 40 program (same shape as Wpe0_prog): once the weapon is used up and
// not already in mode 13, it switches to mode 13 and, for the listed weapon
// types, spawns the matching broken-weapon object at its holder's position,
// plays effect 38 and the breaking sound. Other types only change mode.
//
// The cases are listed in reverse of retail's compare chain, which MWCC
// emits from the last case to the first.

#ifndef RECOVERED_WP40_PROG_CPP
#define RECOVERED_WP40_PROG_CPP

#include "include/vu0.h"

class classCTRL {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR pos;
};

class classOM {
public:
    unsigned char _pad_0[0x390];
    sceVu0FVECTOR m390;
    unsigned char _pad_3a0[0x690 - 0x3a0];
    classCTRL* m690;
};

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char m2;
    unsigned char _pad_3[0x90 - 3];
    sceVu0FVECTOR pos;
    unsigned char _pad_a0[0x382 - 0xa0];
    short m382;
    classCTRL* m384;
    unsigned char _pad_388[0x397 - 0x388];
    signed char m397;
    void status_set(int status);
};

class classWORK_MAN {
public:
    void* malloc(unsigned int kind, unsigned int id, unsigned int type, unsigned int sub);
};

extern classWORK_MAN Work_man;
void Set_all_tbl_efc_pos(unsigned short id, unsigned int flag, float* pos);
void Se_call_broken(classWEAPON* pWep);

void Wp40_prog(classWEAPON* pWep)
{
    classOM* pOm;
    int id;

    if (pWep->m382 <= 0 && pWep->m397 != 13) {
        pWep->status_set(13);
        switch (pWep->m2) {
        case 50: id = 114; break;
        case 52: id = 115; break;
        case 112: id = 116; break;
        case 113: id = 120; break;
        case 114: id = 121; break;
        case 240: id = 106; break;
        case 241: id = 107; break;
        case 242: id = 108; break;
        case 243: id = 109; break;
        case 64: id = 110; break;
        case 65: id = 111; break;
        case 68: id = 112; break;
        case 69: id = 113; break;
        case 73: id = 100; break;
        case 74: id = 101; break;
        case 75: id = 102; break;
        case 76: id = 103; break;
        case 163: id = 99; break;
        default: return;
        }
        pOm = (classOM*)Work_man.malloc(8, id, 0, 0);
        pOm->m690 = pWep->m384;
        sceVu0CopyVector(pOm->m390, pWep->m384->pos);
        Set_all_tbl_efc_pos(38, 1024, pWep->pos);
        Se_call_broken(pWep);
    }
}

#endif
