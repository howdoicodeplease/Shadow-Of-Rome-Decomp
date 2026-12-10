// Recovered from pl_common.cpp: Pl_move_turn at 0x1639f0, 396 bytes.
// Pl_move_turn: case 0 falls into case 1, ternary gives movz

#ifndef RECOVERED_PL_MOVE_TURN_CPP
#define RECOVERED_PL_MOVE_TURN_CPP

// Pl_move_turn (0x1639f0): the player's on-the-spot turn. On entry it
// starts the turn motion for the turn kind, then turns the facing a
// quarter left or right at the stick's speed.

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int no, int attr);
};

class classPLAYER {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno0;                // +0x16
    unsigned char mRno1;                // +0x17
    unsigned char _pad_18[0x20 - 0x18];
    unsigned long mCondition;           // +0x20
    unsigned char _pad_28[0xb2 - 0x28];
    short mDir_y;                       // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;       // +0x21c
    unsigned char _pad_220[0x4ca - 0x220];
    signed char m4ca;                   // +0x4ca
    unsigned char _pad_4cb[0x6b0 - 0x4cb];
    float mInput_level;                 // +0x6b0
};

void Dir_move(short *, short, short);

extern int DAT_005233a4;

unsigned int Pl_move_turn(classPLAYER *pPl)
{
    DAT_005233a4 = 1;
    switch (pPl->mRno0) {
    case 0:
        switch (pPl->mRno1) {
        case 0:
        case 1:
            pPl->mpMotion->set((pPl->m4ca ? 205 : 1) | 0xa00, 16);
            break;
        case 2:
        case 3:
            pPl->mpMotion->set(0xa20, 16);
            break;
        }
        pPl->mRno0++;
    case 1:
        if (!(pPl->mRno1 & 1)) {
            Dir_move(&pPl->mDir_y, pPl->mDir_y - 0x400, (int)pPl->mInput_level << 2);
        } else {
            Dir_move(&pPl->mDir_y, pPl->mDir_y + 0x400, (int)pPl->mInput_level << 2);
        }
        break;
    }
    if (pPl->mRno1 > 1) {
        pPl->mCondition |= 0x84;
    } else {
        pPl->mCondition |= 0x82;
    }
    return 0;
}

#endif
