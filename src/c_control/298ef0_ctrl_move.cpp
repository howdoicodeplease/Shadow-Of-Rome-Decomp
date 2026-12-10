// Recovered from c_control.cpp: ctrl_move at 0x298ef0, 184 bytes.
// Hit_man is gp-relative (.sdata)

#ifndef RECOVERED_CTRL_MOVE_CPP
#define RECOVERED_CTRL_MOVE_CPP

#include "include/vu0.h"

extern unsigned int DAT_004ea180;
extern unsigned int DAT_004ea170;

class classHIT;
class classHIT_MAN {
public:
    void hit_entry(classHIT* pHit);
};

extern classHIT_MAN Hit_man __attribute__((section(".sdata")));

class classCTRL;
typedef void (*CTRL_FUNC)(classCTRL*);

class classCTRL {
public:
    unsigned char m0;
    unsigned char _pad_1[5];
    unsigned short m6;
    unsigned char _pad_8[0x20 - 8];
    unsigned long long m20;
    unsigned long long m28;
    unsigned long long m30;
    unsigned long long m38;
    unsigned char _pad_40[0x90 - 0x40];
    sceVu0FVECTOR pos;
    sceVu0FVECTOR old_pos;
    unsigned char _pad_b0[0x384 - 0xb0];
    unsigned char hit[0x39c - 0x384];
    CTRL_FUNC move_func;
    void ctrl_move();
};

void classCTRL::ctrl_move()
{
    if (DAT_004ea180 & 0x200000) {
        return;
    }
    if ((DAT_004ea170 & 0x200000) && !(m6 & 0x100)) {
        return;
    }
    m28 = m20;
    m20 = 0;
    m38 = m30;
    m30 = 0;
    sceVu0CopyVector(old_pos, pos);
    if ((m0 & 1) && move_func) {
        move_func(this);
    }
    Hit_man.hit_entry((classHIT*)hit);
}

#endif
