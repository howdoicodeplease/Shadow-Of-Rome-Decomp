// Recovered from em44.cpp: em44_move_damage at 0x29f850, 228 bytes.
// exact; d0 > 5 gives slti at

#ifndef RECOVERED_EM44_MOVE_DAMAGE_CPP
#define RECOVERED_EM44_MOVE_DAMAGE_CPP

// em44_move_damage (0x29f850): plays the damage motion picked from the
// hit side and level, then hands back to the move routine.

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int no, int attr);
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;                // +0x16
    unsigned char mRno3;                // +0x17
    unsigned char _pad_18;
    unsigned char mDmg_dir;             // +0x19
    unsigned char _pad_1a[0x30 - 0x1a];
    unsigned long mFlag;                // +0x30
    unsigned char _pad_38[0x214 - 0x38];
    classMOTION_SPLINE *mpMotion;       // +0x214
};

extern "C" int printf(const char *, ...);
extern char DAT_004a0500[];
extern unsigned int DAT_0045b180[];

unsigned int em44_move_damage(classEMNPC_EX *pEm)
{
    int d0;

    switch (pEm->mRno3) {
    case 0:
        d0 = ((pEm->mDmg_dir & 0xf0) >> 3) + (pEm->mDmg_dir & 0xf) - 1;
        if (d0 > 5)
            printf(DAT_004a0500);
        pEm->mpMotion->set(DAT_0045b180[d0], 80);
        pEm->mRno3++;
    case 1:
        if (pEm->mpMotion->end_check(0)) {
            pEm->mRno2 = 0;
            pEm->mRno3 = 0;
        }
        break;
    }
    pEm->mFlag |= 2;
    return 0;
}

#endif
