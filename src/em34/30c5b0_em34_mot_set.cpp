// Recovered from em34.cpp: em34_mot_set at 0x30c5b0, 268 bytes.
// jump table 0x4a0ee0; attr_get(0) & ~0x10

// em34_mot_set at 0x30c5b0, 268 bytes.

#ifndef RECOVERED_EM34_MOT_SET_CPP
#define RECOVERED_EM34_MOT_SET_CPP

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

void em34_mot_set(classEMNPC_EX *pEm, int id, unsigned int hfrm, unsigned int attr)
{
    unsigned int now_attr;

    now_attr = pEm->mpMot->attr_get(0) & ~0x10;
    switch (id) {
    case 0:
        pEm->mpMot->mot_set((hfrm << 8) | 0xd4, attr);
        break;
    case 1:
        if (now_attr & 0x80)
            attr &= ~0x10;
        pEm->mpMot->mot_set((hfrm << 8) | 0xd5, attr);
        break;
    case 2:
        if (!(now_attr & 0x80))
            attr &= ~0x10;
        pEm->mpMot->mot_set((hfrm << 8) | 0xd5, attr | 0x80);
        break;
    case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23:
        break;
    }
}

#endif
