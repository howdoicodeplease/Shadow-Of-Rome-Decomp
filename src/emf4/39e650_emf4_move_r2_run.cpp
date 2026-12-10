#ifndef RECOVERED_EMF4_MOVE_R2_RUN_CPP
#define RECOVERED_EMF4_MOVE_R2_RUN_CPP

// Recovered from emf4.cpp: emf4_move_r2_run at 0x39e650, 168 bytes.
// First rotates the short direction at +0xb2 toward the target using
// Dir_get(this+0x90, this+0x98, this+0x9a0, this+0x9a8) and
// Dir_move(&mB2, dir, 32), then runs the same two-state virtual dispatch as
// the r2 wait leaves: state 0 issues motion id 3105 with arg 64 through the
// third slot and advances; state 1 issues the second slot with 0.
// The floats at 0x90/0x98 precede mpMotion_spline at 0x21c, while 0x9a0 and
// 0x9a8 are after it with a 4-byte hole between them.

short Dir_get(float Pos_x, float Pos_z, float Tgt_x, float Tgt_z);
int Dir_move(short *pDir, short tgt_dir, short add_dir);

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
    unsigned char pad1[0x90 - 0x18];
    float m90;
    unsigned char pad2[0x98 - 0x94];
    float m98;
    unsigned char pad3[0xb2 - 0x9c];
    short mB2;
    unsigned char pad4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion_spline;
    unsigned char pad5[0x9a0 - 0x220];
    float m9a0;
    unsigned char pad6[4];
    float m9a8;
};

void emf4_move_r2_run(classEMNPC_EX *pEm)
{
    short dir = Dir_get(pEm->m90, pEm->m98, pEm->m9a0, pEm->m9a8);
    Dir_move(&pEm->mB2, dir, 32);
    switch (pEm->mRno3) {
    case 0:
        pEm->mpMotion_spline->v2(3105, 64);
        pEm->mRno3++;
        break;
    case 1:
        pEm->mpMotion_spline->v1(0);
        break;
    }
}

#endif
