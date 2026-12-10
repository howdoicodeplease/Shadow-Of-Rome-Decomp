// Recovered from emf2.cpp: emf2_normal_step at 0x381f60, 788 bytes.
// big10 clean C

// Recovered from emf2.cpp: emf2_normal_step at 0x381f60, 788 bytes.
// emf2 side-steps (the step given by its sub state) and moves with it.
// If it may avoid, it counters a player attack with a thrust (40/41), or
// in battle mode or against attack 15 picks one of three dodges at random,
// otherwise it backs off (52); else it waits for the step to end.

#ifndef RECOVERED_EMF2_NORMAL_STEP_CPP
#define RECOVERED_EMF2_NORMAL_STEP_CPP

struct GAME_STATE {
    char pad0[8];
    unsigned char m8;
    unsigned char m9;
    char pad1[0xc - 0xa];
    unsigned char m0c;
    char pad2[0x14 - 0xd];
    short m14;
};
class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void set(unsigned int no, unsigned int attr);
};
class classPLAYER {
public:
    char pad0[0x20];
    unsigned long mCondition;       // +0x20
    char pad1[0x620 - 0x28];
    signed char mCom_attack_id;     // +0x620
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
    unsigned char mEmnpc_rno0;
    unsigned char mEmnpc_rno1;
    unsigned char mEmnpc_rno2;
    unsigned char mEmnpc_rno3;
};
extern GAME_STATE *DAT_004b1ee8 __attribute__((section(".sdata")));
extern char DAT_004e69e0 __attribute__((section(".data")));
extern unsigned int DAT_004ec270;
extern unsigned int DAT_00473970[];

#define RAND() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" void *get_pl_work_adr(void *, int, void *);
extern "C" int emf2_avoid_check(classEMNPC_CORE *);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, int);
extern "C" void Dir_move(short *, short, short);
extern "C" unsigned char motion_no_get(classMOTION_SPLINE *, int);
extern "C" void Pos_set(classEMNPC_CORE *, float, float, float);

void emf2_normal_step(classEMNPC_CORE *pEm)
{
    classPLAYER *pPl = (classPLAYER *)get_pl_work_adr(&DAT_004e69e0, 0, 0);

    switch (pEm->mEmnpc_rno3) {
    case 0:
        pEm->mEmnpc_rno3++;
        DAT_004b1ee8->m8 = 1;
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->set(DAT_00473970[pEm->mEmnpc_rno2] | 0xa00, 64);
        frame_add_set(pEm->mpMotion, 288, 0);
        break;
    case 1:
        Dir_move(&pEm->mB2, DAT_004b1ee8->m14, 64);
        switch (motion_no_get(pEm->mpMotion, 0)) {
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
        if (emf2_avoid_check(pEm)) {
            if (pPl->mCondition & 0x400000000) {
                if (!DAT_004b1ee8->m0c) {
                    DAT_004b1ee8->m9 = 40;
                    *(unsigned int *)&pEm->mEmnpc_rno0 = 0x1001;
                } else {
                    DAT_004b1ee8->m9 = 41;
                    *(unsigned int *)&pEm->mEmnpc_rno0 = 0x1101;
                }
            } else if (DAT_004b1ee8->m0c || pPl->mCom_attack_id == 15) {
                switch (RAND() % 3) {
                case 0:
                    DAT_004b1ee8->m9 = 31;
                    *(unsigned int *)&pEm->mEmnpc_rno0 = 0x10600;
                    break;
                case 1:
                    DAT_004b1ee8->m9 = 30;
                    *(unsigned int *)&pEm->mEmnpc_rno0 = 0x20600;
                    break;
                case 2:
                    DAT_004b1ee8->m9 = 29;
                    *(unsigned int *)&pEm->mEmnpc_rno0 = 0x30600;
                    break;
                }
            } else {
                DAT_004b1ee8->m9 = 52;
                *(unsigned int *)&pEm->mEmnpc_rno0 = 0x402;
            }
            return;
        }
        if (pEm->mpMotion->v1(0)) {
            DAT_004b1ee8->m8 = 0;
        }
        break;
    }
    pEm->m20 |= 2;
}

#endif
