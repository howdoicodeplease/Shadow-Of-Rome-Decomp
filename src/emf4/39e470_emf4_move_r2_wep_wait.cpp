#ifndef RECOVERED_EMF4_MOVE_R2_WEP_WAIT_CPP
#define RECOVERED_EMF4_MOVE_R2_WEP_WAIT_CPP

// Recovered from emf4.cpp: emf4_move_r2_wep_wait at 0x39e470, 128 bytes.
// Identical to emf4_move_r2_wait except the state-0 motion id is 3089 (0xc11).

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

void emf4_move_r2_wep_wait(classEMNPC_EX *pEm)
{
    switch (pEm->mRno3) {
    case 0:
        pEm->mpMotion_spline->v2(3089, 0);
        pEm->mRno3++;
        break;
    case 1:
        pEm->mpMotion_spline->v1(0);
        break;
    }
}

#endif
