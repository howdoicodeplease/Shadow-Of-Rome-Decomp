// Recovered from pl03.cpp: pl03_move_step at 0x2ade10, 348 bytes.
// Fable clean C

#ifndef RECOVERED_PL03_MOVE_STEP_CPP
#define RECOVERED_PL03_MOVE_STEP_CPP

// Recovered from pl03.cpp: pl03_move_step at 0x2ade10.
#ifndef RECOVERED_pl03_move_step_CPP
#define RECOVERED_pl03_move_step_CPP

#include "include/vu0.h"

class classMOTION {
public:
    virtual void v0();
    virtual int v1(int);
    virtual void v4(int, int);
};

class classPLAYER {
public:
    char pad0[0x16];
    unsigned char m16;              // +0x16
    char pad17[0x20 - 0x17];
    unsigned long mCondition;       // +0x20
    char pad28[0xb2 - 0x28];
    short mDir_y;                   // +0xb2
    char padb4[0x21c - 0xb4];
    classMOTION *m21c;              // +0x21c
    char pad220[0x240 - 0x220];
    float m240;                     // +0x240
    char pad244[0x6b0 - 0x244];
    float m6b0;                     // +0x6b0
    char pad6b4[0x6bc - 0x6b4];
    short m6bc;                     // +0x6bc
};

unsigned int pl03_move_step(classPLAYER *pPl)
{
    unsigned int ret_flag = 0;
    *(int *)0x5233a4 = 0;
    switch (pPl->m16) {
    case 0:
        pPl->m16 = pPl->m16 + 1;
    case 1:
        switch (((pPl->mDir_y - pPl->m6bc) + 512 & 0xfff) >> 10) {
        case 1:
            pPl->m21c->v4(1308, 64);
            pPl->m240 = -Vu0IntToFloat((int)pPl->m6b0) / 64.0f;
            pPl->mCondition |= 0x80;
            break;
        case 3:
            pPl->m21c->v4(1309, 64);
            pPl->m240 = (float)Vu0FloatToInt(pPl->m6b0) / 64.0f;
            pPl->mCondition |= 0x100;
            break;
        }
        break;
    }
    pPl->mCondition |= 0x40;
    return ret_flag;
}

#endif

#endif
