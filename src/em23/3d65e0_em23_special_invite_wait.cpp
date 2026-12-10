// Recovered from em23.cpp: em23_special_invite_wait at 0x3d65e0, 264 bytes.
// Invite wait: state 0 bumps state+0x1e, plays com_wep(4,189) with m4c9=49, and plays frame 2659/64 plus func_23e230(384/256) unless func_23e590 returns 99; state 1 runs Dir_move with blend 48 and clears m8.

#ifndef RECOVERED_EM23_SPECIAL_INVITE_WAIT_CPP
#define RECOVERED_EM23_SPECIAL_INVITE_WAIT_CPP

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    char pad1[0x14 - 9];
    short m14;
    char pad2[0x1e - 0x16];
    short m1e;
    char pad3[0x24 - 0x20];
    unsigned char m24;
};
class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classEMNPC_CORE {
public:
    char pad0[0xb2 - 0x0];
    short mB2;
    char pad1[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;
    char pad2[0x4c9 - 0x220];
    unsigned char m4c9;
    char pad3[0x73b - 0x4ca];
    unsigned char m73b;
};
extern GAME_STATE *DAT_004b1fe4 __attribute__((section(".sdata")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern "C" void *get_pl_work_adr(void *, int, void *);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" unsigned char func_23e590(classMOTION_SPLINE *, int);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void Dir_move(short *, short, short);

void em23_special_invite_wait(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        DAT_004b1fe4->m8 = 1;
        DAT_004b1fe4->m1e++;
        pEm->m4c9 = 49;
        com_wep_ex_motion_set(pEm, 4, 189);
        if (func_23e590(pEm->mpMotion, 0) != 99) {
            pEm->mpMotion->frame_add_set(2659, 64);
            func_23e230(pEm->mpMotion, DAT_004b1fe4->m24 ? 384 : 256, 0);
        }
    case 1:
        Dir_move(&pEm->mB2, DAT_004b1fe4->m14, 48);
        DAT_004b1fe4->m8 = 0;
        break;
    }
}

#endif
