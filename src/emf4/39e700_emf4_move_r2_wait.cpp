#ifndef RECOVERED_EMF4_MOVE_R2_WAIT_CPP
#define RECOVERED_EMF4_MOVE_R2_WAIT_CPP

// Recovered from emf4.cpp: emf4_move_r2_wait at 0x39e700, 128 bytes.
// Two-state virtual dispatch on mRno3: state 0 issues motion id 3101 (0xc1d)
// through the model's third virtual slot and advances the state; state 1
// issues the second virtual slot with 0.  The model is mpMotion_spline at
// +0x21c.  CodeWarrior's vtable layout puts the first virtual at +0x8, so the
// second/third slots are +0xc/+0x10.

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual void v1(int);
    virtual void v2(int, int);
};

class classEMNPC_EX {
public:
    unsigned char pad0[0x17];
    unsigned char mRno3;
    unsigned char pad1[0x21c - 0x18];
    classMOTION_SPLINE *mpMotion_spline;
};

void emf4_move_r2_wait(classEMNPC_EX *pEm)
{
    switch (pEm->mRno3) {
    case 0:
        pEm->mpMotion_spline->v2(3101, 0);
        pEm->mRno3++;
        break;
    case 1:
        pEm->mpMotion_spline->v1(0);
        break;
    }
}

#endif
