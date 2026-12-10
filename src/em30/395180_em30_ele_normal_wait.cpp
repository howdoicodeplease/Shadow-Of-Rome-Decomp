#ifndef RECOVERED_EM30_ELE_NORMAL_WAIT_CPP
#define RECOVERED_EM30_ELE_NORMAL_WAIT_CPP

// Recovered from em30.cpp: em30_ele_normal_wait at 0x395180, 176 bytes.
// Calls classWORK_MAN::get_pl_work_adr on the 0x4e69e0 instance (absolute
// .data addressing, not gp), then in state 0 increments +0x73b, sets the
// gp-relative GAME_STATE +8 byte (0x4b1f14, .sdata), calls
// classCHARACTER::com_wep_ex_motion_set(this, 0, 0) and requests spline frame
// 0xa00 with blend 80; state 1 calls Dir_move on the +0xb2 short with the
// GAME_STATE +0x14 short and 64, then clears the +8 byte.

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    char pad1[0x14 - 0x9];
    short m14;
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual void v1();
    virtual void frame_add_set(int frame, int blend);
};

class classEMNPC_CORE {
public:
    char pad0[0xb2];
    short mB2;
    char pad1[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;
    char pad2[0x73b - 0x220];
    unsigned char m73b;
};

extern GAME_STATE *DAT_004b1f14
    __attribute__((section(".sdata")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern "C" void *get_pl_work_adr(void *, int, void *);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" int Dir_move(short *, short, short);

void em30_ele_normal_wait(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        DAT_004b1f14->m8 = 1;
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(0xa00, 80);
    case 1:
        Dir_move(&pEm->mB2, DAT_004b1f14->m14, 64);
        DAT_004b1f14->m8 = 0;
        break;
    }
}

#endif
