// Recovered from c_colosseum.cpp: battle_ctrl_set at 0x36c960, 328 bytes.

// battle_ctrl_set at 0x36c960, 328 bytes.

#ifndef RECOVERED_BATTLE_CTRL_SET_CPP
#define RECOVERED_BATTLE_CTRL_SET_CPP

#include "include/vu0.h"

class classENEMY_MAN;
struct EM_DENSITY_WORK;

class classCOLOSSEUM {
public:
    unsigned char _pad_0[0x25];
    signed char mBattle_ctrl_type; // +0x25
    unsigned char _pad_26[2];
    unsigned int mpBattle_ctrl_prog_adr; // +0x28

    void battle_ctrl_set(int type);
};

extern unsigned int DAT_00473110[] __attribute__((section(".data")));
extern int DAT_004c8a60 __attribute__((section(".data")));
extern int DAT_004c8a70 __attribute__((section(".data")));
extern int DAT_004e7ce0 __attribute__((section(".data")));

extern "C" void FUN_00125d58(void *, int, int);
extern "C" EM_DENSITY_WORK * density_check_init(classENEMY_MAN *, float *,
                                                float *, float *, float);

void classCOLOSSEUM::battle_ctrl_set(int type)
{
    sceVu0FVECTOR base;
    sceVu0FVECTOR size;
    sceVu0FVECTOR center;

    mBattle_ctrl_type = (signed char)type;
    mpBattle_ctrl_prog_adr = DAT_00473110[type];

    FUN_00125d58((char *)this + 0x2c, 0, 0x40);

    switch (mBattle_ctrl_type) {
    case 0:
    case 4:
        break;
    case 1:
        sceVu0CopyVector(base, (const float *)&DAT_004c8a60);
        base[1] = 0.0f;
        sceVu0SubVector(size, (float *)&DAT_004c8a70,
                        (float *)&DAT_004c8a60);
        sceVu0DivVector(center, size, 6.0f);
        density_check_init((classENEMY_MAN *)&DAT_004e7ce0, base, size,
                           center, 500.0f);
        break;
    case 2: {
        unsigned int * p = (unsigned int *)((char *)this + 0x2c);
        for (int i = 0; i < 2; i++) {
            p[6 + i] = 0;
        }
        break;
    }
    case 3:
        *(unsigned char *)0x4e7ced = 1;
        break;
    case 5:
    case 6:
        *(unsigned char *)0x4e7e9f = 1;
        *(unsigned char *)0x4e7ea0 = 1;
        break;
    }
}

#endif
