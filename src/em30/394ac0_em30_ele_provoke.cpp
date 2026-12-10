// Recovered from em30.cpp: em30_ele_provoke at 0x394ac0, 364 bytes.
// Ele provoke: state 0 sets m8, com_wep(0,0), frame 0x10000aca/64 and the se_call_setid_com(0x2a30090c,mE0+0x2b0) effect; state 1 plays frame 2560/80 when the work+0x18 target byte 0x9a9 is 36, otherwise clears m8; state 2 clears m8 unless the byte is 36.

#ifndef RECOVERED_EM30_ELE_PROVOKE_CPP
#define RECOVERED_EM30_ELE_PROVOKE_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classEMNPC_CORE {
public:
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    char pad0[0x21c - 3];
    classMOTION_SPLINE *mpMotion;
    char pad1[0x73b - 0x220];
    unsigned char m73b;
};
struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
};
extern GAME_STATE *DAT_004b1f14 __attribute__((section(".sdata")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern "C" void *get_pl_work_adr(void *, int, void *);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void se_call_setid_com__FUiUiUcUcPfUiScUc(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);

void em30_ele_provoke(classEMNPC_CORE *pEm)
{
    unsigned char *p = (unsigned char *)pEm;
    void *work;
    unsigned int target;
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    work = (void *)DAT_004b1f14;
    target = *(unsigned int *)((char *)work + 0x18);
    switch (p[0x73b]) {
    case 0:
        p[0x73b]++;
        DAT_004b1f14->m8 = 1;
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(0x10000aca, 64);
        se_call_setid_com__FUiUiUcUcPfUiScUc(0x2a30090c, (unsigned int)pEm,
            p[1], p[2],
            (float *)(*(unsigned int *)(p + 0xe0) + 0x2b0), 0, 0, 0);
        break;
    case 1:
        if (pEm->mpMotion->v1(0) != 0) {
            if (*(unsigned char *)((char *)target + 0x9a9) != 36) {
                DAT_004b1f14->m8 = 0;
                break;
            }
            p[0x73b]++;
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->frame_add_set(2560, 80);
        }
        break;
    case 2:
        if (*(unsigned char *)((char *)target + 0x9a9) != 36)
            DAT_004b1f14->m8 = 0;
        break;
    }
}

#endif
