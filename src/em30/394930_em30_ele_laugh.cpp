// Recovered from em30.cpp: em30_ele_laugh at 0x394930, 392 bytes.
// Ele laugh: state 0 sets m8, com_wep(0,0), frame 0x20000aca/64 and se_call_setid_com(0x2230090a,mE0+0x2b0); state 1 on the motion end re-reads the work and plays frame 2560/80 when work+0x30 bit 3 is set, else clears m8; state 2 clears m8 unless bit 3 is set.

#ifndef RECOVERED_EM30_ELE_LAUGH_CPP
#define RECOVERED_EM30_ELE_LAUGH_CPP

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

void em30_ele_laugh(classEMNPC_CORE *pEm)
{
    unsigned char *p = (unsigned char *)pEm;
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (p[0x73b]) {
    case 0:
        p[0x73b]++;
        DAT_004b1f14->m8 = 1;
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(0x20000aca, 64);
        se_call_setid_com__FUiUiUcUcPfUiScUc(0x2230090a, (unsigned int)pEm,
            p[1], p[2],
            (float *)(*(unsigned int *)(p + 0xe0) + 0x2b0), 0, 0, 0);
        break;
    case 1:
        if (pEm->mpMotion->v1(0) != 0) {
            void *work = get_pl_work_adr(&DAT_004e69e0, 0, 0);
            if ((*(unsigned long long *)((char *)work + 0x30) & 8) == 0) {
                DAT_004b1f14->m8 = 0;
            } else {
                p[0x73b]++;
                com_wep_ex_motion_set(pEm, 0, 0);
                pEm->mpMotion->frame_add_set(2560, 80);
            }
        }
        break;
    case 2: {
        void *work = get_pl_work_adr(&DAT_004e69e0, 0, 0);
        if ((*(unsigned long long *)((char *)work + 0x30) & 8) == 0)
            DAT_004b1f14->m8 = 0;
        break;
    }
    }
}

#endif
