// Recovered from em09.cpp: em09_mot_set at 0x303d40, 756 bytes.
// small clean C

// em09_mot_set at 0x303d40, 756 bytes.

#ifndef RECOVERED_EM09_MOT_SET_CPP
#define RECOVERED_EM09_MOT_SET_CPP

#include "include/vu0.h"

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int);
    virtual void set(unsigned int, unsigned int);
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x21c];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
};

extern unsigned int attr_get(classMOTION_SPLINE *, unsigned int);

void em09_mot_set(classEMNPC_EX *pEm, int id, unsigned int hfrm, unsigned int attr)
{
    unsigned int now_attr;

    now_attr = attr_get(pEm->mpMotion_spline, 0) & ~0x10;
    switch (id) {
    case 0:
        pEm->mpMotion_spline->set(hfrm << 8, attr);
        break;
    case 10:
        pEm->mpMotion_spline->set(hfrm << 8 | 0x6d, attr);
        break;
    case 1:
        if ((now_attr & 0x80)) {
            attr &= ~0x10;
        }
        pEm->mpMotion_spline->set(hfrm << 8 | 1, attr);
        break;
    case 11:
        if ((now_attr & 0x80)) {
            attr &= ~0x10;
        }
        pEm->mpMotion_spline->set(hfrm << 8 | 0x31, attr);
        break;
    case 2:
        if (!(now_attr & 0x80)) {
            attr &= ~0x10;
        }
        pEm->mpMotion_spline->set(hfrm << 8 | 1, attr | 0x80);
        break;
    case 12:
        if (!(now_attr & 0x80)) {
            attr &= ~0x10;
        }
        pEm->mpMotion_spline->set(hfrm << 8 | 0x31, attr | 0x80);
        break;
    case 3:
    case 9:
        pEm->mpMotion_spline->set(hfrm << 8 | 1, attr);
        break;
    case 13:
        if (!(now_attr & 0x80)) {
            attr &= ~0x10;
        }
        pEm->mpMotion_spline->set(hfrm << 8 | 0x32, attr);
        break;
    case 4:
    case 8:
        pEm->mpMotion_spline->set(hfrm << 8 | 1, attr);
        break;
    case 14:
        if (!(now_attr & 0x80)) {
            attr &= ~0x10;
        }
        pEm->mpMotion_spline->set(hfrm << 8 | 0x32, attr | 0x80);
        break;
    case 5:
        pEm->mpMotion_spline->set(hfrm << 8 | 2, attr);
        break;
    case 6:
    case 7:
        pEm->mpMotion_spline->set(hfrm << 8 | 3, attr);
        break;
    case 15:
        pEm->mpMotion_spline->set(hfrm << 8 | 0x41, attr);
        break;
    case 24:
        pEm->mpMotion_spline->set(hfrm << 8, attr);
        break;
    }
}

#endif
