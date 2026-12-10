#ifndef RECOVERED_EMF4_MOVE_R2_WEP_FREE_CPP
#define RECOVERED_EMF4_MOVE_R2_WEP_FREE_CPP

// Recovered from emf4.cpp: emf4_move_r2_wep_free at 0x39e320, 160 bytes.
// State 0 issues motion id 3090 (0xc12) with arg 0x40040 through the third
// virtual slot and advances; state 1 issues the second slot with 0, and when
// that returns non-zero sets bit 1 of the 64-bit word at +0x20 and moves the
// state to 3.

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
    unsigned char pad1[0x20 - 0x18];
    unsigned long m20;
    unsigned char pad2[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion_spline;
};

void emf4_move_r2_wep_free(classEMNPC_EX *pEm)
{
    switch (pEm->mRno3) {
    case 0:
        pEm->mpMotion_spline->v2(3090, 0x40040);
        pEm->mRno3++;
        break;
    case 1:
        if (pEm->mpMotion_spline->v1(0) != 0) {
            pEm->m20 |= 2;
            pEm->mRno3 = 3;
        }
        break;
    }
}

#endif
