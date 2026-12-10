// Recovered from em23.cpp: em23_special_leave_jump at 0x3d5ef0, 256 bytes.
// Leave jump: state 0 plays frame 2786/64 with com_wep_ex_motion_set(4,176) and func_23e230 with 384/256 from state+0x24; state 1 sets m4cd on bit 22 and clears m8 when the motion ends.

#ifndef RECOVERED_EM23_SPECIAL_LEAVE_JUMP_CPP
#define RECOVERED_EM23_SPECIAL_LEAVE_JUMP_CPP

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    char pad1[0x24 - 9];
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
    char pad0[0x21c];
    classMOTION_SPLINE *mpMotion;
    char pad1[0x4cd - 0x220];
    unsigned char m4cd;
    char pad2[0x73b - 0x4ce];
    unsigned char m73b;
};
extern GAME_STATE *DAT_004b1fe4 __attribute__((section(".sdata")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern "C" void *get_pl_work_adr(void *, int, void *);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" int func_23e470(classMOTION_SPLINE *, int);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);

void em23_special_leave_jump(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        DAT_004b1fe4->m8 = 1;
        com_wep_ex_motion_set(pEm, 4, 176);
        pEm->mpMotion->frame_add_set(2786, 64);
        func_23e230(pEm->mpMotion, DAT_004b1fe4->m24 ? 384 : 256, 0);
    case 1:
        if ((func_23e470(pEm->mpMotion, 0) & 0x400000) != 0)
            pEm->m4cd = 1;
        if (pEm->mpMotion->v1(0) != 0)
            DAT_004b1fe4->m8 = 0;
        break;
    }
}

#endif
