// Recovered from wep_opt.cpp: Wpbc_prog at 0x26c620, 488 bytes.
// Wpbc prog

// Recovered from wep_opt.cpp: Wpbc_prog at 0x26c620, 488 bytes.
// Weapon bc program. While the damage look is active (+0x4 == 1) it hides
// one more part each time durability drops below another fifth (from the
// "r" part list for type 188, otherwise the "l" list), clearing +0x540 at the last
// step. Once used up and not already in mode 13, it spawns the broken object
// for its type (96 for 188, 97 for 190) at its holder's position, plays
// effect 37 and the breaking sound, clears flag bit 1 and switches to mode 13.

#ifndef RECOVERED_WPBC_PROG_CPP
#define RECOVERED_WPBC_PROG_CPP

#include "include/vu0.h"

class classMODEL_BASE {
public:
    unsigned char _pad_0[1];
    int get_parts_no(unsigned int id);
    void parts_disp_off(int no);
};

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
    unsigned char _pad_3;
    unsigned char m4;
    unsigned char _pad_5;
    unsigned short m6;
    unsigned char _pad_8[0x48];
    classMODEL_BASE mModel;
    unsigned char _pad_51[0x90 - 0x51];
    sceVu0FVECTOR pos;
    unsigned char _pad_a0[0x380 - 0xa0];
    short m380;
    short m382;
    classCTRL* m384;
    unsigned char _pad_388[0x397 - 0x388];
    signed char m397;
    unsigned char _pad_398[0x540 - 0x398];
    unsigned char m540;
    void status_set(int status);
};

class classWORK_MAN {
public:
    void* malloc(unsigned int kind, unsigned int id, unsigned int type, unsigned int sub);
};

extern classWORK_MAN Work_man;
void Set_all_tbl_efc_pos(unsigned short id, unsigned int flag, float* pos);
void Se_call_broken(classWEAPON* pWep);

void Wpbc_prog(classWEAPON* pWep)
{
    unsigned int parts_id_r[4] = { 0x4125bef7, 0x61153b19, 0xa13642d5, 0x0104b73b };
    unsigned int parts_id_l[4] = { 0x413234de, 0xa12a9e5b, 0x6139cb61, 0x014161e4 };
    int i;
    classOM* pOm;
    unsigned char id;

    if (pWep->m4 == 1) {
        for (i = 0; i < 4; i++) {
            if (pWep->m382 < pWep->m380 * (4 - i) / 5) {
                if (pWep->m2 == 188) {
                    pWep->mModel.parts_disp_off(pWep->mModel.get_parts_no(parts_id_r[i]));
                } else {
                    pWep->mModel.parts_disp_off(pWep->mModel.get_parts_no(parts_id_l[i]));
                }
                if (i == 3) {
                    pWep->m540 = 0;
                }
            }
        }
    }
    if (pWep->m382 <= 0 && pWep->m397 != 13) {
        switch (pWep->m2) {
        case 188: id = 96; break;
        case 190: id = 97; break;
        }
        pOm = (classOM*)Work_man.malloc(8, id, 0, 0);
        pOm->m690 = pWep->m384;
        sceVu0CopyVector(pOm->m390, pWep->m384->pos);
        Set_all_tbl_efc_pos(37, 1024, pWep->pos);
        Se_call_broken(pWep);
        pWep->m6 &= ~2;
        pWep->status_set(13);
    }
}

#endif
