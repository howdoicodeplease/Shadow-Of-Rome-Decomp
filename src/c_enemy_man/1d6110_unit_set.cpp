// Recovered from c_enemy_man.cpp: unit_set at 0x1d6110, 856 bytes.
// unit_set

#ifndef RECOVERED_UNIT_SET_CPP
#define RECOVERED_UNIT_SET_CPP

#include "include/vu0.h"

class classEMNPC_UNIT;
class classWORLD_UNIT;
class classWORLD_UNIT_MAN;
struct ENEMY_SET_INFO;

class classENEMY_MAN {
public:
    classEMNPC_UNIT * unit_set(int set_no, ENEMY_SET_INFO * pInfo, float * pos, int dir_y, int area_no, int msg_no, int sub_type);
};

extern classWORLD_UNIT_MAN DAT_00526aa0;
extern "C" classWORLD_UNIT * malloc(classWORLD_UNIT_MAN *, unsigned int, unsigned int, unsigned int, unsigned int);
extern "C" void unit_wep_set_common(classENEMY_MAN *, classEMNPC_UNIT *, unsigned char, unsigned int *, unsigned int);
extern "C" void item_info_init(classEMNPC_UNIT *);
extern "C" void item_info_set(classEMNPC_UNIT *, int, int);

#define IB(o) (*(unsigned char *)((char *)pInfo + (o)))
#define EB(o) (*(unsigned char *)((char *)pEm + (o)))
#define EH(o) (*(short *)((char *)pEm + (o)))
#define EW(o) (*(unsigned int *)((char *)pEm + (o)))

classEMNPC_UNIT * classENEMY_MAN::unit_set(int set_no, ENEMY_SET_INFO * pInfo, float * pos, int dir_y, int area_no, int msg_no, int sub_type)
{
    classEMNPC_UNIT * pEm;
    int i;
    signed char wep_id;

    pEm = (classEMNPC_UNIT *)malloc(&DAT_00526aa0, IB(1) + 0x40, IB(2), 0, IB(3));
    if (!pEm) {
        return 0;
    }
    sceVu0CopyVector((float *)((char *)pEm + 0x70), pos);
    EH(0x80) = (short)dir_y;
    EB(5) = set_no;
    EB(0x84) = IB(12);
    EB(0x85) = IB(13);
    EB(0x86) = IB(4);
    EB(0x10) = IB(5);
    EB(0x11) = sub_type;
    *(int *)((char *)pEm + 0x44) = area_no;
    EH(0x82) = (short)area_no;
    { unsigned char w = IB(6); unit_wep_set_common(this, pEm, w, (unsigned int *)((char *)pInfo + 32), 0); }
    unit_wep_set_common(this, pEm, IB(7), (unsigned int *)((char *)pInfo + 48), 1);
    unit_wep_set_common(this, pEm, IB(8), (unsigned int *)((char *)pInfo + 64), 10);
    unit_wep_set_common(this, pEm, IB(9), (unsigned int *)((char *)pInfo + 80), 6);
    unit_wep_set_common(this, pEm, IB(14), (unsigned int *)((char *)pInfo + 96), 7);
    unit_wep_set_common(this, pEm, IB(10), (unsigned int *)((char *)pInfo + 112), 11);
    EB(0xce4) = IB(11);
    item_info_init(pEm);
    for (i = 0; i < IB(11); i++) {
        item_info_set(pEm, i, *(unsigned short *)((char *)(i * 4) + (int)pInfo + 0x80));
    }
    if (IB(15) & 0x01) EW(0xc60) |= 0x20000;
    if (IB(15) & 0x02) EW(0xc60) |= 0x40000;
    if (IB(15) & 0x04) EW(0xc60) |= 0x20000000;
    if (IB(15) & 0x08) EW(0xc60) |= 0x4;
    if (IB(15) & 0x10) EW(0xc60) |= 0x20;
    if (IB(15) & 0x20) EW(0xc60) |= 0x40000000;
    if (IB(15) & 0x40) EW(0xc60) |= 0x80000000;
    if (IB(15) & 0x80) {
        EW(0xc60) |= 0x800000;
        *(int *)((char *)pEm + 0xcf4) = ~sub_type;
    }
    if (IB(18) & 0x01) EW(0xc60) |= 0x100;
    if (msg_no >= 0) {
        EB(0xce8) = 1;
        EH(0xce6) = msg_no;
    } else {
        EB(0xce8) = 0;
    }
    EW(0xc60) |= 0x40;
    EH(0xcec) = -1;
    EH(0xcee) = (*(unsigned short *)((char *)pInfo + 16) >> 8) & 0xff;
    return pEm;
}

#endif
