// Recovered from c_efc09.cpp: Set_sand_attack_efc at 0x1cde70, 240 bytes.
// sound-attribute buffer is 16-byte aligned on the stack

#ifndef RECOVERED_SET_SAND_ATTACK_EFC_CPP
#define RECOVERED_SET_SAND_ATTACK_EFC_CPP

#include "include/vu0.h"

class classADJ_SCR_MAN;
class classEFFECT;

class classSND_ATR {
public:
    int get_sndatr_id(unsigned char (*pSd_id)[4], float * pos, float field_size);
};

extern classADJ_SCR_MAN DAT_004c8a60;
extern classSND_ATR DAT_004b1f54 __attribute__((section(".sdata")));

int Adj_scr_floor_height_check(classADJ_SCR_MAN * pManager, float * pos0, float (*pIs_pos)[4], float (*pIs_normal)[4]);
classEFFECT * Set_tbl_efc_pos(unsigned short id, unsigned short type, unsigned int attr, float * pos);

unsigned int Set_sand_attack_efc(float * pos)
{
    unsigned char sndatr[4] __attribute__((aligned(16)));
    unsigned int ret;

    if (Adj_scr_floor_height_check(&DAT_004c8a60, pos, (float (*)[4])0x70000010, (float (*)[4])0x70000020) == 0) {
        sceVu0CopyVector((float *)0x70000010, pos);
    }
    DAT_004b1f54.get_sndatr_id(&sndatr, (float *)0x70000010, 5.0f);
    if (sndatr[0] == 5 || sndatr[0] == 6) {
        Set_tbl_efc_pos(7, 2, 1024, pos);
        Set_tbl_efc_pos(7, 3, 1024, pos);
        ret = 2;
    } else {
        Set_tbl_efc_pos(7, 0, 1024, pos);
        Set_tbl_efc_pos(7, 1, 1024, pos);
        ret = 2;
    }
    return ret;
}

#endif
