#ifndef RECOVERED_EM29_MOT_SET_CPP
#define RECOVERED_EM29_MOT_SET_CPP

// Recovered from em29_mot_set.cpp: em29_mot_set at 0x314d70, 140 bytes.
// Clears the spline frame through 0x23e2d0(mpMotion_spline, 0), then a switch
// over id with cases 0..24: only case 0 plays hfrm << 8 with ttr through
// the third spline virtual (+0x10).  MWCC emits a 25-entry jump table; it must
// be pinned at 0x4a1080 (--rodata 0x4a1080).  All other ids fall to the epilogue.

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual void v1(int);
    virtual void v2(int, int);
};

class classEMNPC_EX {
public:
    char pad0[0x21c];
    classMOTION_SPLINE *mpMotion_spline;
};

extern "C" void ext_0023e2d0(classMOTION_SPLINE *, int);

void em29_mot_set(classEMNPC_EX *pEm, int id, unsigned int hfrm,
          unsigned int attr)
{
    ext_0023e2d0(pEm->mpMotion_spline, 0);
    switch (id) {
    case 0:
        pEm->mpMotion_spline->v2(hfrm << 8, attr);
        break;
    case 1: case 2: case 3: case 4: case 5: case 6: case 7:
    case 8: case 9: case 10: case 11: case 12: case 13: case 14:
    case 15: case 16: case 17: case 18: case 19: case 20: case 21:
    case 22: case 23: case 24:
        break;

    }
}

#endif
