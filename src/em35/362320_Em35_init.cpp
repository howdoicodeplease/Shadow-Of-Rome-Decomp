// Recovered from em35.cpp: Em35_init at 0x362320, 216 bytes.
// Em35 init: runs Em03_init, installs handler 0x362140 at m6c8, sets m710 bits 0x3200, clears 0x100000, equips weapons 191/192 (parent 8/9) unless the area global at 0x4be2e8 is 16/18/22/100, writes m75e=-1 and runs Hp_bar_init(1).

#ifndef RECOVERED_EM35_INIT_CPP
#define RECOVERED_EM35_INIT_CPP

class classEMNPC_CORE;
extern char S_362140[];
extern unsigned short DAT_004be2e8 __attribute__((section(".data")));
extern "C" void Em03_init(classEMNPC_CORE *);
extern "C" void *weapon_equip(classEMNPC_CORE *, int, int, int, int, void *, int);
extern "C" void Hp_bar_init(unsigned char);

void Em35_init(classEMNPC_CORE *pEm)
{
    unsigned char *p = (unsigned char *)pEm;
    Em03_init(pEm);
    *(unsigned int *)(p + 0x6c8) = (unsigned int)S_362140;
    *(unsigned int *)(p + 0x710) |= 0x3200;
    *(unsigned int *)(p + 0x710) &= 0xffefffff;
    switch (DAT_004be2e8) {
    case 16: case 18: case 22: case 100:
        break;
    default:
        weapon_equip(pEm, 191, 0, 0, 8, 0, -1);
        weapon_equip(pEm, 192, 0, 0, 9, 0, -1);
        break;
    }
    *(signed char *)(p + 0x75e) = -1;
    Hp_bar_init(1);
}

#endif
