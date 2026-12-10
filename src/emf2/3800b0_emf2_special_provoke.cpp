// Recovered from emf2.cpp: emf2_special_provoke at 0x3800b0, 320 bytes.
// big10 clean C

// emf2_special_provoke at 0x3800b0, 320 bytes.
// State 0 starts the provoke (sets the attack state and guard 49). State 1
// plays motion 2671 and sets bit 25 of the condition word. State 2 turns
// toward the target, plays the provoke voice at frame 60 and clears the
// attack state and guard when the motion ends.

#ifndef RECOVERED_EMF2_SPECIAL_PROVOKE_CPP
#define RECOVERED_EMF2_SPECIAL_PROVOKE_CPP

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    char pad1[0x14 - 9];
    short m14;
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_set(int frame, int blend);
    unsigned int frame_no_get(unsigned int no);
};

class classEMNPC_CORE {
public:
    char pad0[0x20];
    unsigned long mCondition;
    char pad1[0xb2 - 0x28];
    short mB2;
    char pad2[0xe0 - 0xb4];
    char *me0;
    char pad3[0x21c - 0xe4];
    classMOTION_SPLINE *mpMotion;
    char pad4[0x4c9 - 0x220];
    unsigned char mGuard_flag;
    char pad5[0x73b - 0x4ca];
    unsigned char m73b;
};

class classWORK_MAN {
public:
    void *get_pl_work_adr(int no, void *p);
};

extern GAME_STATE *DAT_004b1ee8 __attribute__((section(".sdata")));
extern classWORK_MAN DAT_004e69e0;
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void Dir_move(short *, short, short);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);

void emf2_special_provoke(classEMNPC_CORE *pEm)
{
    DAT_004e69e0.get_pl_work_adr(0, 0);
    switch (pEm->m73b) {
    case 0:
        pEm->m73b++;
        DAT_004b1ee8->m8 = 1;
        pEm->mGuard_flag = 49;
    case 1:
        pEm->m73b++;
        com_wep_ex_motion_set(pEm, 1, 0);
        pEm->mpMotion->frame_set(2671, 64);
        pEm->mCondition |= 0x2000000;
        break;
    case 2:
        Dir_move(&pEm->mB2, DAT_004b1ee8->m14, 64);
        if (pEm->mpMotion->frame_no_get(0) == 60)
            se_call_setid_com(0x2cf2090b, (unsigned int)pEm, 2, 242, (float *)(pEm->me0 + 688), 0, 0, 0);
        if (pEm->mpMotion->v1(0) != 0) {
            DAT_004b1ee8->m8 = 0;
            pEm->mGuard_flag = 0;
        }
        break;
    }
}

#endif
