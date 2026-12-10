#ifndef RECOVERED_EMF2_NORMAL_SIT_WALK_CPP
#define RECOVERED_EMF2_NORMAL_SIT_WALK_CPP

// Recovered from emf2.cpp: emf2_normal_sit_walk at 0x3818f0, 364 bytes.
// State 0 advances m73b, sets the 0x4b1ee8 +8 byte, calls
// com_wep_ex_motion_set and switches on m73a: 0/3 request table 0x473990[m73a]
// | 0xa00 with blend 64, 1/2 request it | 0x310a00 with blend 192.  State 1
// runs Dir_move and clears +8 when the second motion virtual is nonzero.  Every
// exit ORs 0x80 into pEm+0x20.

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
};

class classEMNPC_CORE {
public:
    char pad0[0xb2];
    short mB2;
    char pad1[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;
    char pad2[0x73a - 0x220];
    unsigned char m73a;
    unsigned char m73b;
};

extern GAME_STATE *DAT_004b1ee8
    __attribute__((section(".sdata")));
extern int DAT_00473990[] __attribute__((section(".data")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern "C" void *get_pl_work_adr(void *, int, void *);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" int Dir_move(short *, short, short);

void emf2_normal_sit_walk(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        DAT_004b1ee8->m8 = 1;
        com_wep_ex_motion_set(pEm, 0, 0);
        switch (pEm->m73a) {
        case 0:
        case 3:
            pEm->mpMotion->frame_add_set(
                DAT_00473990[pEm->m73a] | 0xa00, 64);
            break;
        case 1:
        case 2:
            pEm->mpMotion->frame_add_set(
                DAT_00473990[pEm->m73a] | 0x310a00, 192);
            break;
        }
        break;
    case 1:
        Dir_move(&pEm->mB2, DAT_004b1ee8->m14, 64);
        if (pEm->mpMotion->v1(0) != 0)
            DAT_004b1ee8->m8 = 0;
        break;
    }
    *(unsigned long long *)((char *)pEm + 0x20) |= 0x80;
}

#endif
