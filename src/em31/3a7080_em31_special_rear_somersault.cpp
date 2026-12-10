// Recovered from em31.cpp: em31_special_rear_somersault at 0x3a7080, 264 bytes.
// Rear somersault: frame 2567/64; state 1 runs em31_avoid_check on bit 17 and, when it succeeds, stores state+9=60 and m738=3074 before breaking; otherwise clears m8 when the motion ends.

#ifndef RECOVERED_EM31_SPECIAL_REAR_SOMERSAULT_CPP
#define RECOVERED_EM31_SPECIAL_REAR_SOMERSAULT_CPP

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    unsigned char m9;
    char pad1[0x14 - 0xa];
    short m14;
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
    char pad2[0x73b - 0x220];
    unsigned char m73b;
};
extern GAME_STATE *DAT_004b1f4c __attribute__((section(".sdata")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern "C" void *get_pl_work_adr(void *, int, void *);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" int func_23e470(classMOTION_SPLINE *, int);
extern "C" int func_3a42c0(classEMNPC_CORE *);

void em31_special_rear_somersault(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        DAT_004b1f4c->m8 = 1;
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(2567, 64);
        break;
    case 1:
        if ((func_23e470(pEm->mpMotion, 0) & 0x20000) != 0) {
            if (func_3a42c0(pEm) != 0) {
                DAT_004b1f4c->m9 = 60;
                *(int *)((char *)pEm + 0x738) = 3074;
                break;
            }
        }
        if (pEm->mpMotion->v1(0) != 0)
            DAT_004b1f4c->m8 = 0;
        break;
    }
}

#endif
