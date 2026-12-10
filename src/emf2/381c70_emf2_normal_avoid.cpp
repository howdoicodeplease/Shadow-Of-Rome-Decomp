// Recovered from emf2.cpp: emf2_normal_avoid at 0x381c70, 452 bytes.
// Normal avoid: state 0 advances, sets m8, com_wep(0,0), plays DAT_00473980[m73a]|0xa00 with blend 64 and func_23e230(288,0); state 1 Dir_move to m14 with blend 64, then a motion switch (5: Pos_set(0,0,5), 6: (0,0,-5), 7: (6,0,0), 8: (-6,0,0)); clears m8 on motion end; tail ORs 2.

#ifndef RECOVERED_EMF2_NORMAL_AVOID_CPP
#define RECOVERED_EMF2_NORMAL_AVOID_CPP

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    char pad1[0x14 - 0x9];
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
    char pad3[0x73a - 0x220];
    unsigned char m73a;
    unsigned char m73b;
};
extern GAME_STATE *DAT_004b1ee8 __attribute__((section(".sdata")));
extern int DAT_00473980[] __attribute__((section(".data")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern "C" void *get_pl_work_adr(void *, int, void *);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" int Dir_move(short *pDir, short tgt_dir, short add_dir);
extern "C" void Pos_set(void *, float, float, float);

void emf2_normal_avoid(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        DAT_004b1ee8->m8 = 1;
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(DAT_00473980[pEm->m73a] | 0xa00, 64);
        func_23e230(pEm->mpMotion, 288, 0);
        break;
    case 1: {
        Dir_move(&pEm->mB2, DAT_004b1ee8->m14, 64);
        switch (pEm->mpMotion->motion_no_get(0) & 0xff) {
        case 5:
            Pos_set(pEm, 0.0f, 0.0f, 5.0f);
            break;
        case 6:
            Pos_set(pEm, 0.0f, 0.0f, -5.0f);
            break;
        case 7:
            Pos_set(pEm, 6.0f, 0.0f, 0.0f);
            break;
        case 8:
            Pos_set(pEm, -6.0f, 0.0f, 0.0f);
            break;
        }
        if (pEm->mpMotion->v1(0) != 0)
            DAT_004b1ee8->m8 = 0;
        break;
    }
    }
    *(unsigned long long *)((char *)pEm + 0x20) |= 2;
}

#endif
