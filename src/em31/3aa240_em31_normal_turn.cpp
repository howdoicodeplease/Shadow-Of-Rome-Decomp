// Recovered from em31.cpp: em31_normal_turn at 0x3aa240, 384 bytes.
// Normal turn: state 0 advances, sets m8, and unless motion_no_get(0) is 48 runs com_wep(0,0) and frame 2608/64; state 1 Dir_move to m14 with blend 64 and falls into state 2: func_3a42c0 success sets m9=60 and m738=3074 and returns before the tail; otherwise on motion end a frame-3 result sets m750=3, motion_adj_neck_dir(-1), com_wep(0,0) and frame 2608/64, then clears m8; tail ORs 1.

#ifndef RECOVERED_EM31_NORMAL_TURN_CPP
#define RECOVERED_EM31_NORMAL_TURN_CPP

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
    unsigned char motion_no_get(unsigned int work_attr);
};
class classEMNPC_CORE {
public:
    char pad0[0x20];
    unsigned long long m20;
    char pad1[0xb2 - 0x28];
    short mB2;
    char pad2[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;
    char pad3[0x738 - 0x220];
    union {
        int m738;
        struct {
            char pad[3];
            unsigned char m73b;
        } b;
    } u;
    char pad4[0x750 - 0x73c];
    short m750;
};
extern GAME_STATE *DAT_004b1f4c __attribute__((section(".sdata")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern "C" void *get_pl_work_adr(void *, int, void *);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" int func_3a42c0(classEMNPC_CORE *);
extern "C" int Dir_move(short *pDir, short tgt_dir, short add_dir);
extern "C" void motion_adj_neck_dir(classEMNPC_CORE *, int);

void em31_normal_turn(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->u.b.m73b) {
    case 0:
        pEm->u.b.m73b++;
        DAT_004b1f4c->m8 = 1;
        if (pEm->mpMotion->motion_no_get(0) != 48) {
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->frame_add_set(2608, 64);
        }
        break;
    case 1:
        Dir_move(&pEm->mB2, DAT_004b1f4c->m14, 64);
    case 2:
        if (func_3a42c0(pEm) != 0) {
            DAT_004b1f4c->m9 = 60;
            pEm->u.m738 = 3074;
            return;
        }
        if (pEm->mpMotion->v1(0) != 0) {
            if ((pEm->mpMotion->motion_no_get(0) & 0xff) == 3) {
                pEm->m750 = 3;
                motion_adj_neck_dir(pEm, -1);
                com_wep_ex_motion_set(pEm, 0, 0);
                pEm->mpMotion->frame_add_set(2608, 64);
            }
            DAT_004b1f4c->m8 = 0;
        }
        break;
    }
    *(unsigned long long *)((char *)pEm + 0x20) |= 1;
}

#endif
