// Recovered from em23.cpp: em23_special_invite_start at 0x3d66f0, 264 bytes.
// Invite start: frame 2658/64 with com_wep(4,189), m4c9=49 and the m1d/m1e state markers; func_23e230 picks 384/256 from state+0x24; state 1 runs Dir_move with blend 48 and clears m8.

#ifndef RECOVERED_EM23_SPECIAL_INVITE_START_CPP
#define RECOVERED_EM23_SPECIAL_INVITE_START_CPP

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    char pad1[0x14 - 9];
    short m14;
    char pad2[0x1d - 0x16];
    unsigned char m1d;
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
extern "C" int func_23e470(classMOTION_SPLINE *, int);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void Dir_move(short *, short, short);

void em23_special_invite_start(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        DAT_004b1fe4->m8 = 1;
        DAT_004b1fe4->m1d = 1;
        DAT_004b1fe4->m1e = 0;
        pEm->m4c9 = 49;
        com_wep_ex_motion_set(pEm, 4, 189);
        pEm->mpMotion->frame_add_set(2658, 64);
        func_23e230(pEm->mpMotion, DAT_004b1fe4->m24 ? 384 : 256, 0);
        break;
    case 1:
        Dir_move(&pEm->mB2, DAT_004b1fe4->m14, 48);
        if (pEm->mpMotion->v1(0) != 0)
            DAT_004b1fe4->m8 = 0;
        break;
    }
}

#endif
