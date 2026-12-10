// Recovered from em23.cpp: em23_special_avoid_step at 0x3d6420, 436 bytes.
// Special avoid step: state 0 advances, sets m8, com_wep(4,189) and plays DAT_004857c0[m73a]|0xa00 with blend 64; state 1 Dir_move to m14 with blend 48, then a motion_no_get switch (5: Pos_set(0,0,5), 6: (0,0,-5), 7: (3,0,0), 8: (-3,0,0)); clears m8 on motion end; tail ORs 2.

#ifndef RECOVERED_EM23_SPECIAL_AVOID_STEP_CPP
#define RECOVERED_EM23_SPECIAL_AVOID_STEP_CPP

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
extern GAME_STATE *DAT_004b1fe4 __attribute__((section(".sdata")));
extern int DAT_004857c0[] __attribute__((section(".data")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern "C" void *get_pl_work_adr(void *, int, void *);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" int Dir_move(short *pDir, short tgt_dir, short add_dir);
extern "C" void Pos_set(void *, float, float, float);

void em23_special_avoid_step(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        DAT_004b1fe4->m8 = 1;
        com_wep_ex_motion_set(pEm, 4, 189);
        pEm->mpMotion->frame_add_set(DAT_004857c0[pEm->m73a] | 0xa00, 64);
        break;
    case 1:
        Dir_move(&pEm->mB2, DAT_004b1fe4->m14, 48);
        switch (pEm->mpMotion->motion_no_get(0) & 0xff) {
        case 5:
            Pos_set(pEm, 0.0f, 0.0f, 5.0f);
            break;
        case 6:
            Pos_set(pEm, 0.0f, 0.0f, -5.0f);
            break;
        case 7:
            Pos_set(pEm, 3.0f, 0.0f, 0.0f);
            break;
        case 8:
            Pos_set(pEm, -3.0f, 0.0f, 0.0f);
            break;
        }
        if (pEm->mpMotion->v1(0) != 0)
            DAT_004b1fe4->m8 = 0;
        break;
    }
    *(unsigned long long *)((char *)pEm + 0x20) |= 2;
}

#endif
