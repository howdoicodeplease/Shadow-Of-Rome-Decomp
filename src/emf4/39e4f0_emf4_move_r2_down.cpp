#ifndef RECOVERED_EMF4_MOVE_R2_DOWN_CPP
#define RECOVERED_EMF4_MOVE_R2_DOWN_CPP

// Recovered from emf4.cpp: emf4_move_r2_down at 0x39e4f0, 224 bytes.
// Four-state virtual machine on mRno3: state 0 issues motion id 2253 and
// advances; state 1 waits on the second virtual slot, then issues id 3118
// with arg 0x40040 and advances; state 2 waits on the second slot and
// advances.  Cases listed 0,1,2 give retail's descending 2/1/0 dispatch.

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int);
    virtual void v2(int, int);
};

class classEMNPC_EX {
public:
    unsigned char pad0[0x17];
    unsigned char mRno3;
    unsigned char pad1[0x21c - 0x18];
    classMOTION_SPLINE *mpMotion_spline;
};

void emf4_move_r2_down(classEMNPC_EX *pEm)
{
    switch (pEm->mRno3) {
    case 0:
        pEm->mpMotion_spline->v2(2253, 0);
        pEm->mRno3++;
        break;
    case 1:
        if (pEm->mpMotion_spline->v1(0) != 0) {
            pEm->mpMotion_spline->v2(3118, 0x40040);
            pEm->mRno3++;
        }
        break;
    case 2:
        if (pEm->mpMotion_spline->v1(0) != 0)
            pEm->mRno3++;
        break;
    }
}

#endif
