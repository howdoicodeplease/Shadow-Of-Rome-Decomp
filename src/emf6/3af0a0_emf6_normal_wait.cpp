// Recovered from emf6.cpp: emf6_normal_wait at 0x3af0a0, 548 bytes.
// big10 clean C

// Recovered from emf6.cpp: emf6_normal_wait at 0x3af0a0, 548 bytes.
// emf6 stands and waits. In battle it keeps (or starts) the guard-wait
// motion and turns to its chosen direction until the motion ends or the
// player comes within 200 units; out of battle it sometimes plays an idle
// stretch, otherwise the plain wait, and turns with its target.

#ifndef RECOVERED_EMF6_NORMAL_WAIT_CPP
#define RECOVERED_EMF6_NORMAL_WAIT_CPP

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
};
class classEMNPC_CORE {
public:
    char pad0[0x20];
    unsigned long mCondition;       // +0x20
    char pad0b[0xb2 - 0x28];
    short mDir_y;                   // +0xb2
    char pad1[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    char pad2[0x514 - 0x220];
    classEMNPC_CORE *mpTarget;      // +0x514
    char pad3[0x73b - 0x518];
    unsigned char mEmnpc_rno3;      // +0x73b
};

extern EMF6_FREE *DAT_004b1f58 __attribute__((section(".sdata")));
extern classWORK_MAN DAT_004e69e0;
extern unsigned int DAT_004ec270;

#define RAND() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" classPLAYER *get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" void com_wep_ex_motion_set(classEMNPC_CORE *, int, int);
extern "C" unsigned char motion_no_get(classMOTION_SPLINE *, int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, int);
extern "C" int Dir_move(short *, short, short);

void emf6_normal_wait(classEMNPC_CORE *pEm)
{
    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    switch (pEm->mEmnpc_rno3) {
    case 0:
        pEm->mEmnpc_rno3++;
        DAT_004b1f58->m8 = 1;
        com_wep_ex_motion_set(pEm, 0, 0);
        if (DAT_004b1f58->m0a) {
            if (motion_no_get(pEm->mpMotion, 0) != 48) {
                pEm->mpMotion->set(2608, 64);
            }
        } else {
            switch (RAND() & 0xf) {
            case 5:
                pEm->mpMotion->set(2601, 64);
                frame_add_set(pEm->mpMotion, 192, 0);
                break;
            default:
                if (motion_no_get(pEm->mpMotion, 0) != 0) {
                    pEm->mpMotion->set(2560, 64);
                }
                break;
            }
        }
        break;
    case 1:
        if (DAT_004b1f58->m0a) {
            Dir_move(&pEm->mDir_y, DAT_004b1f58->m14, 64);
            if (pEm->mpMotion->v1(0) || DAT_004b1f58->m10 < 200.0f) {
                DAT_004b1f58->m8 = 0;
            }
        } else {
            Dir_move(&pEm->mDir_y, pEm->mpTarget->mDir_y, 64);
            if (pEm->mpMotion->v1(0)) {
                DAT_004b1f58->m8 = 0;
            }
        }
        break;
    }
    pEm->mCondition |= 1;
}

#endif
