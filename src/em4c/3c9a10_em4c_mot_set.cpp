// Recovered from em4c.cpp: em4c_mot_set at 0x3c9a10, 312 bytes.
// jump table 0x4aede0

// em4c_mot_set at 0x3c9a10, 312 bytes.

#ifndef RECOVERED_EM4C_MOT_SET_CPP
#define RECOVERED_EM4C_MOT_SET_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void mot_set(unsigned int mot, unsigned int attr);
    unsigned int attr_get(unsigned int no);
    int motion_no_get(unsigned int no);
};

struct EM4C_FREE {
    short mSe_timer;                // +0x0
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x21c - 0xa0];
    classMOTION_SPLINE *mpMot;      // +0x21c
    unsigned char _pad_220[0x9a0 - 0x220];
    EM4C_FREE mFree;                // +0x9a0
};

extern "C" void se_call(unsigned int, classEMNPC_EX *, float *, unsigned int, signed char, unsigned char);

void em4c_mot_set(classEMNPC_EX *pEm, int id, unsigned int hfrm, unsigned int attr)
{
    EM4C_FREE *pFree;

    pEm->mpMot->attr_get(0);
    pFree = &pEm->mFree;
    switch (id) {
    case 0:
    case 10:
        pEm->mpMot->mot_set(hfrm << 8, attr);
        break;
    case 1:
    case 11:
        pEm->mpMot->mot_set((hfrm << 8) | 1, attr);
        break;
    case 5:
        if ((unsigned char)pEm->mpMot->motion_no_get(0) != 2 && pFree->mSe_timer <= 0) {
            se_call(0x104c090a, pEm, pEm->mPos, 0, 0, 0);
            pFree->mSe_timer = 120;
        }
        pEm->mpMot->mot_set((hfrm << 8) | 2, attr);
        break;
    case 2: case 3: case 4: case 6: case 7: case 8: case 9: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25: case 26: case 27: case 28:
        break;
    }
}

#endif
