// Recovered from em47.cpp: em47_move01_run_start at 0x3d0b00, 320 bytes.
// em47_move01_run_start

#ifndef RECOVERED_EM47_MOVE01_RUN_START_CPP
#define RECOVERED_EM47_MOVE01_RUN_START_CPP

// em47_move01_run_start at 0x3d0b00 (320 bytes, em47.cpp).

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int motion_end_check(int no);
    virtual void motion_set(int no, int blend);
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[27];
    unsigned char mFree3;      // +0x1b
    unsigned char _pad_1c[0x90 - 0x1c];
    float mPos[4];             // +0x90
    unsigned char _pad_a0[0x21c - 0xa0];
    classMOTION_SPLINE * mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x738 - 0x220];
    unsigned char mEmnpc_rno0; // +0x738
    unsigned char mEmnpc_rno1; // +0x739
};

extern unsigned int DAT_00552548;

extern "C" void se_call(unsigned int, void *, float *, unsigned int, signed char, unsigned char);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);

void em47_move01_run_start(classEMNPC_EX * pEm)
{
    pEm->mFree3 = 1;
    switch (pEm->mEmnpc_rno1) {
    case 0:
        pEm->mpMotion_spline->motion_set(2607, 64);
        DAT_00552548 |= 1;
        pEm->mEmnpc_rno1++;
        se_call(0x1647090a, pEm, pEm->mPos, 0, 0, 0);
    case 1:
        if (pEm->mpMotion_spline->motion_end_check(0)) {
            frame_add_set(pEm->mpMotion_spline, 0, 0);
            *(unsigned int *)&pEm->mEmnpc_rno0 = 2;
            se_call(0x1c20b00, pEm, pEm->mPos, 0, 0, 0);
        }
        break;
    case 2:
        if (pEm->mpMotion_spline->motion_end_check(0)) {
            frame_add_set(pEm->mpMotion_spline, 0, 0);
            *(unsigned int *)&pEm->mEmnpc_rno0 = 2;
        }
        break;
    }
}

#endif
