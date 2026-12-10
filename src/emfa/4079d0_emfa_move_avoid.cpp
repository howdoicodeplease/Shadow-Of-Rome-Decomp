#ifndef RECOVERED_EMFA_MOVE_AVOID_CPP
#define RECOVERED_EMFA_MOVE_AVOID_CPP

// Recovered from emfa.cpp: emfa_move_avoid at 0x4079d0, 404 bytes.
// Avoid starter.  Sets condition bit 1.  State m73a == 0 clears pFree->m17
// and dispatches on m739: 0 draws from the 0x4ec270 LCG/XOR, and when the
// low bit is set calls se_call(0x28fa0900, pEm, (float *)(pEm+0x90), 0, 0, 0),
// then sets byte +0x4cd = 20 and motion 226; 1/2/3 select motions 6/7/8.
// The 0x1b6aa0/0x1b6e60 pair runs, mot_no | 0xa00 plays with blend 64 and
// m73a advances.  State 1 calls 0x23e230(spline, 0, 0) and returns 1 when the
// second spline virtual (+0xc) is non-zero.  Everything else returns 0.
// The m739 dispatch is a switch 0..3 (retail probes 3,2,1,0 with bodies
// ascending).  mot_no = 226 must be written before the se_call so its li
// fills the beqz delay and the m4cd store fills the closing b delay.

extern unsigned int DAT_004ec270;

struct EMFA_FREE {
    int m0;
    int m4;
    int m8;
    short mc;
    short me;
    char pad10[0x14 - 0x10];
    short m14;
    unsigned char m16;
    unsigned char m17;
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int);
    virtual void v2(int, int);
};

class classEMNPC_EX {
public:
    char pad0[0x20];
    unsigned long mCondition;
    char pad1[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion_spline;
    char pad2[0x4cd - 0x220];
    unsigned char m4cd;
    char pad3[0x739 - 0x4ce];
    unsigned char m739;
    unsigned char m73a;
    char pad4[0x9a0 - 0x73b];
    unsigned char mEmnpc_free[96];
};

extern "C" int ext_001b6aa0(classEMNPC_EX *, int);
extern "C" void ext_001b6e60(classEMNPC_EX *, int, int);
extern "C" void ext_0023e230(classMOTION_SPLINE *, int, int);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int,
                        signed char, unsigned char);

unsigned char emfa_move_avoid(classEMNPC_EX *pEm)
{
    EMFA_FREE *pFree = (EMFA_FREE *)((char *)pEm + 0x9a0);
    unsigned int mot_no;
    int r2;
    pEm->mCondition |= 2;
    switch (pEm->m73a) {
    case 0:
        pFree->m17 = 0;
        switch (pEm->m739) {
        case 0: {
            unsigned int r = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^
                             0x873ca9e5;
            DAT_004ec270 = r;
            mot_no = 226;
            if (r & 1)
                se_call(0x28fa0900u, (unsigned int)pEm,
                        (float *)((char *)pEm + 0x90), 0, 0, 0);
            pEm->m4cd = 20;
            break;
        }
        case 1:
            mot_no = 6;
            break;
        case 2:
            mot_no = 7;
            break;
        case 3:
            mot_no = 8;
            break;
        }
        r2 = ext_001b6aa0(pEm, 0);
        ext_001b6e60(pEm, r2, 0);
        pEm->mpMotion_spline->v2(mot_no | 0xa00, 64);
        pEm->m73a++;
        break;
    case 1:
        if (pEm->mpMotion_spline->v1(0) != 0) {
            ext_0023e230(pEm->mpMotion_spline, 0, 0);
            return 1;
        }
        break;
    }
    return 0;
}

#endif
