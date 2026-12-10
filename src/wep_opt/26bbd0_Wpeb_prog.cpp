// Recovered from wep_opt.cpp: Wpeb_prog at 0x26bbd0, 200 bytes.
// kind switch cases in ascending order

#ifndef RECOVERED_WPEB_PROG_CPP
#define RECOVERED_WPEB_PROG_CPP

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
    unsigned char kind;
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

void Wpeb_prog(classWEAPON* pWep)
{
    classOM* pOm;
    int id;
    if (pWep->m382 <= 0 && pWep->m397 != 13) {
        pWep->status_set(13);
        switch (pWep->kind) {
        case 235:
            id = 104;
            break;
        case 236:
            id = 105;
            break;
        default:
            return;
        }
        pOm = (classOM*)Work_man.malloc(8, id, 0, 0);
        pOm->m690 = pWep->m384;
        sceVu0CopyVector(pOm->m390, pWep->m384->pos);
        Set_all_tbl_efc_pos(38, 1024, pWep->pos);
        Se_call_broken(pWep);
    }
}

#endif
