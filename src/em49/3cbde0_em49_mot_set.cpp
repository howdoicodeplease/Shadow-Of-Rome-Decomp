// Recovered from em49.cpp: em49_mot_set at 0x3cbde0, 300 bytes.
// em49_mot_set (rodata jump table 0x4aee80)

#ifndef RECOVERED_EM49_MOT_SET_CPP
#define RECOVERED_EM49_MOT_SET_CPP

// em49_mot_set  0x3cbde0  (300 bytes)
// Em49 motion set: maps the motion id to its motion bank entry and starts it
// with the given hold frame and attributes.

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void mot_set(unsigned int mot, unsigned int attr);
    unsigned int attr_get(unsigned int no);
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x21c];
    classMOTION_SPLINE *mpMot;      // +0x21c
};

void em49_mot_set(classEMNPC_EX *pEm, int id, unsigned int hfrm, unsigned int attr)
{
    pEm->mpMot->attr_get(0);
    switch (id) {
    case 0:
        pEm->mpMot->mot_set(hfrm << 8, attr);
        break;
    case 1:
        pEm->mpMot->mot_set((hfrm << 8) | 3, attr);
        break;
    case 5:
        pEm->mpMot->mot_set((hfrm << 8) | 5, attr);
        break;
    case 22:
        pEm->mpMot->mot_set((hfrm << 8) | 1, attr);
        break;
    case 25:
        pEm->mpMot->mot_set((hfrm << 8) | 4, attr);
        break;
    // the motion ids without a motion here, listed so MWCC builds the
    // 29-entry jump table
    case 2: case 3: case 4: case 6:
    case 7: case 8: case 9: case 10:
    case 11: case 12: case 13: case 14:
    case 15: case 16: case 17: case 18:
    case 19: case 20: case 21: case 23:
    case 24: case 26: case 27: case 28:
        break;
    }
}

#endif
