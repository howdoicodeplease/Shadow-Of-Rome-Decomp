// Recovered from c_adj_scr.cpp: gate_key_calc at 0x157e80, 232 bytes.
// group1 clean C

#ifndef RECOVERED_GATE_KEY_CALC_CPP
#define RECOVERED_GATE_KEY_CALC_CPP

// Recovered from c_adj_scr.cpp: classADJ_SCR::gate_key_calc at 0x157e80, 232 bytes.
// Collision key bits of the owner character: guard (0x400), side 1/2
// (0x100/0x200) and the manager's per-team masks (0x1000/0x2000).

struct ADJ_SCR_OWNER {
    unsigned char m0;
    unsigned char mState;          // +0x001
    unsigned char _pad_2[0x450 - 0x2];
    unsigned char mTeam;           // +0x450
    unsigned char _pad_451[0x4c8 - 0x451];
    signed char mSide;             // +0x4c8
    unsigned char _pad_4c9[0x6fa - 0x4c9];
    signed char mGuard;            // +0x6fa
};

struct ADJ_SCR_MAN {
    unsigned char _pad_0[0x60];
    unsigned char mMask0;          // +0x60
    unsigned char mMask1;          // +0x61
};

class classADJ_SCR {
public:
    ADJ_SCR_MAN *mpManager;        // +0x00
    ADJ_SCR_OWNER *mpOwner;        // +0x04
    unsigned int gate_key_calc();
};

unsigned int classADJ_SCR::gate_key_calc()
{
    ADJ_SCR_OWNER *pOwner = mpOwner;
    unsigned int key = 0;

    if (pOwner == 0) {
        return key;
    }
    if (pOwner->mState != 0) {
        if (pOwner->mState != 2 && pOwner->mState != 1) {
            return key;
        }
        if (pOwner->mGuard != 0) {
            key |= 0x400;
        }
    }
    if (pOwner->mSide == 1) {
        key |= 0x100;
    }
    if (pOwner->mSide == 2) {
        key |= 0x200;
    }
    if (pOwner->mSide != 0 && mpManager != 0 && (mpManager->mMask0 & (1 << pOwner->mTeam))) {
        key |= 0x1000;
    }
    if (mpManager != 0 && (mpManager->mMask1 & (1 << pOwner->mTeam))) {
        key |= 0x2000;
    }
    return key;
}

#endif
