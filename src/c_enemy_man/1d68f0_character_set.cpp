// Recovered from c_enemy_man.cpp: character_set at 0x1d68f0, 972 bytes.
// character_set

#ifndef RECOVERED_CHARACTER_SET_CPP
#define RECOVERED_CHARACTER_SET_CPP

#include "include/vu0.h"

class classCHARACTER;
class classEMNPC_CORE;
class classWORK_MAN;
struct ENEMY_SET_INFO;

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mId;              // +0x02
};

class classENEMY_MAN {
public:
    classCHARACTER * character_set(int set_no, ENEMY_SET_INFO * pInfo, float * pos, int dir_y, int msg_no, int sub_type);
};

extern int DAT_004e7f54[];
extern int DAT_004e7fcc[];
extern int DAT_004e69e0;

extern "C" classEMNPC_CORE * malloc(classWORK_MAN *, unsigned int, unsigned int, unsigned int, unsigned int);
extern "C" classWEAPON * wep_set_common(classENEMY_MAN *, classEMNPC_CORE *, unsigned int, unsigned int *, unsigned int);
extern "C" void item_info_init(classCHARACTER *);
extern "C" void item_info_set(classCHARACTER *, int, int);
extern "C" int com_wep_motion_id_get(classCHARACTER *, int);

#define IB(o) (*(unsigned char *)((char *)pInfo + (o)))
#define EB(o) (*(unsigned char *)((char *)pEm + (o)))
#define ESB(o) (*(signed char *)((char *)pEm + (o)))
#define EH(o) (*(short *)((char *)pEm + (o)))
#define EW(o) (*(unsigned int *)((char *)pEm + (o)))

classCHARACTER * classENEMY_MAN::character_set(int set_no, ENEMY_SET_INFO * pInfo, float * pos, int dir_y, int msg_no, int sub_type)
{
    classWEAPON * pWep_rh;
    classEMNPC_CORE * pEm;
    int i;

    pEm = malloc((classWORK_MAN *)&DAT_004e69e0, IB(1), IB(2), 0, IB(3));
    if (!pEm) {
        return 0;
    }
    sceVu0CopyVector((float *)((char *)pEm + 0x390), pos);
    EH(0x3a0) = 0;
    EH(0x3a2) = (short)dir_y;
    EH(0x3a4) = 0;
    EB(5) = set_no;
    EB(0x450) = IB(12);
    EB(0x451) = IB(13);
    EB(0x452) = IB(4);
    EB(0x10) = IB(5);
    EB(0x11) = sub_type;
    pWep_rh = wep_set_common(this, pEm, IB(6), (unsigned int *)((char *)pInfo + 32), 0);
    wep_set_common(this, pEm, IB(7), (unsigned int *)((char *)pInfo + 48), 1);
    wep_set_common(this, pEm, IB(8), (unsigned int *)((char *)pInfo + 64), 10);
    wep_set_common(this, pEm, IB(9), (unsigned int *)((char *)pInfo + 80), 6);
    wep_set_common(this, pEm, IB(14), (unsigned int *)((char *)pInfo + 96), 7);
    wep_set_common(this, pEm, IB(10), (unsigned int *)((char *)pInfo + 112), 11);
    EB(0x5d0) = IB(11);
    item_info_init((classCHARACTER *)pEm);
    for (i = 0; i < IB(11); i++) {
        item_info_set((classCHARACTER *)pEm, i, *(unsigned short *)((char *)(i * 4) + (int)pInfo + 0x80));
    }
    if (IB(15) & 0x01) EW(0x710) |= 0x20000;
    if (IB(15) & 0x02) EW(0x710) |= 0x40000;
    if (IB(15) & 0x04) EW(0x710) |= 0x20000000;
    if (IB(15) & 0x08) EW(0x710) |= 0x4;
    if (IB(15) & 0x10) EW(0x710) |= 0x20;
    if (IB(15) & 0x20) EW(0x710) |= 0x40000000;
    if (IB(15) & 0x40) EW(0x710) |= 0x80000000;
    if (IB(15) & 0x80) {
        EW(0x710) |= 0x800000;
        *(int *)((char *)pEm + 0x6f0) = sub_type;
    }
    if (IB(18) & 0x01) EW(0x710) |= 0x100;
    if (msg_no >= 0) {
        EB(0x757) = 1;
        EH(0x758) = msg_no;
    } else {
        EB(0x757) = 0;
    }
    EW(0x710) |= 0x40;
    EH(0x718) = -1;
    if (pWep_rh) {
        EH(0x718) = com_wep_motion_id_get((classCHARACTER *)pEm, pWep_rh->mId);
    }
    EH(0x71a) = (*(unsigned short *)((char *)pInfo + 16) >> 8) & 0xff;
    if (!ESB(0x7c4)) {
        DAT_004e7f54[EB(0x450)]++;
        ESB(0x7c4) = 1;
    }
    if (!ESB(0x7c5)) {
        DAT_004e7fcc[EB(0x450)]++;
        ESB(0x7c5) = 1;
    }
    return (classCHARACTER *)pEm;
}

#endif
