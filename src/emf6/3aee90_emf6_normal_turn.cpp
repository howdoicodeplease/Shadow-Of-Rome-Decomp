// Recovered from emf6.cpp: emf6_normal_turn at 0x3aee90, 520 bytes.
// big10 clean C

// Recovered from emf6.cpp: emf6_normal_turn at 0x3aee90, 520 bytes.
// emf6 turns: when the turn it wants is small (under 512) it plays a
// short left or right step-turn, otherwise it takes the guard-wait pose; in
// battle it turns to its chosen direction, and after a step-turn it resets
// its neck before going back to the wait.

#ifndef RECOVERED_EMF6_NORMAL_TURN_CPP
#define RECOVERED_EMF6_NORMAL_TURN_CPP

class classWORK_MAN;
class classPLAYER;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void set(unsigned int no, unsigned int attr);
};
struct EMF6_FREE {
    unsigned char pad0[8];
    unsigned char m8;               // +0x8
    unsigned char pad9;
    unsigned char m0a;              // +0xa
    unsigned char pad0b[5];
    float m10;                      // +0x10
    short m14;                      // +0x14
    short m16;                      // +0x16
};
class classEMNPC_CORE {
public:
    char pad0[0x20];
    unsigned long mCondition;       // +0x20
    char pad0b[0xb2 - 0x28];
    short mDir_y;                   // +0xb2
    char pad1[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    char pad2[0x73b - 0x220];
    unsigned char mEmnpc_rno3;      // +0x73b
    char pad4[0x750 - 0x73c];
    short mNeck_adj_flag;           // +0x750
};

extern EMF6_FREE *DAT_004b1f58 __attribute__((section(".sdata")));
extern classWORK_MAN DAT_004e69e0;
extern "C" classPLAYER *get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" void com_wep_ex_motion_set(classEMNPC_CORE *, int, int);
extern "C" unsigned char motion_no_get(classMOTION_SPLINE *, int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, int);
extern "C" int Dir_move(short *, short, short);
extern "C" void motion_adj_neck_dir(classEMNPC_CORE *, int);

void emf6_normal_turn(classEMNPC_CORE *pEm)
{
    short diff;

    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->mEmnpc_rno3) {
    case 0:
        pEm->mEmnpc_rno3++;
        DAT_004b1f58->m8 = 1;
        diff = (2048 - DAT_004b1f58->m16) & 0xfff;
        if ((diff < 0 ? -diff : diff) < 512) {
            pEm->mEmnpc_rno3++;
            com_wep_ex_motion_set(pEm, 0, 0);
            if (diff < 0) {
                pEm->mpMotion->set(2564, 64);
            } else {
                pEm->mpMotion->set(2563, 64);
            }
            frame_add_set(pEm->mpMotion, 384, 0);
        } else if (motion_no_get(pEm->mpMotion, 0) != 48) {
            com_wep_ex_motion_set(pEm, 1, 0);
            pEm->mpMotion->set(2608, 64);
        }
        break;
    case 1:
        Dir_move(&pEm->mDir_y, DAT_004b1f58->m14, 64);
        DAT_004b1f58->m8 = 0;
        break;
    case 2:
        if (pEm->mpMotion->v1(0)) {
            unsigned char no = motion_no_get(pEm->mpMotion, 0);

            if (no == 3 || no == 4) {
                pEm->mNeck_adj_flag = 2;
                motion_adj_neck_dir(pEm, 10);
                pEm->mpMotion->set(2608, 64);
            }
            DAT_004b1f58->m8 = 0;
        }
        break;
    }
    pEm->mCondition |= 1;
}

#endif
