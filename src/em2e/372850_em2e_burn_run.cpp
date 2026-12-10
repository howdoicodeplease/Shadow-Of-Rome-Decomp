// Recovered from em2e.cpp: em2e_burn_run at 0x372850, 204 bytes.
// Burn run: state 0 clears pEm+0x9d1, plays frame 2727/64, applies neck -1 and m750=1 and advances; state 1 plays func_23e230 and sets m739=1; tail ORs 8.

#ifndef RECOVERED_EM2E_BURN_RUN_CPP
#define RECOVERED_EM2E_BURN_RUN_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classEMNPC_EX {
public:
    unsigned char m0;
    char pad0[0x16];
    unsigned char m17;
    char pad1[0x20 - 0x18];
    unsigned long long m20;
    char pad2[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion;
    char pad3[0x739 - 0x220];
    unsigned char m739;
    char pad4[0x750 - 0x73a];
    short m750;
    char pad5[0x9a0 - 0x752];
    unsigned char m9a0[0x40];
};
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void motion_adj_neck_dir(void *, int);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);

void em2e_burn_run(classEMNPC_EX *pEm)
{
    unsigned char *w = (unsigned char *)pEm + 0x9a0;
    switch (pEm->m17) {
    case 0:
        w[0x31] = 0;
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(2727, 64);
        motion_adj_neck_dir(pEm, -1);
        pEm->m750 = 1;
        pEm->m17++;
    case 1:
        if (pEm->mpMotion->v1(0) != 0) {
            func_23e230(pEm->mpMotion, 0, 0);
            pEm->m739 = 1;
        }
        break;
    }
    *(unsigned long long *)((char *)pEm + 0x20) |= 8;
}

#endif
