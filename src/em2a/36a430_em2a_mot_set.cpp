// Recovered from em2a.cpp: em2a_mot_set at 0x36a430, 204 bytes.
// 29-case mot_set dispatcher: case 0 plays hfrm<<8/attr, case 22 plays 242/attr, case 23 plays 243/attr, all other ids fall to the epilogue; table at 0x4a2130.

#ifndef RECOVERED_EM2A_MOT_SET_CPP
#define RECOVERED_EM2A_MOT_SET_CPP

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

void em2a_mot_set(classEMNPC_EX *pEm, int id, unsigned int hfrm,
          unsigned int attr)
{
    ext_0023e2d0(pEm->mpMotion_spline, 0);
    switch (id) {
    case 0:
        pEm->mpMotion_spline->v2(hfrm << 8, attr);
        break;
    case 22:
        pEm->mpMotion_spline->v2(242, attr);
        break;
    case 23:
        pEm->mpMotion_spline->v2(243, attr);
        break;
    case 1: case 2: case 3: case 4: case 5: case 6: case 7:
    case 8: case 9: case 10: case 11: case 12: case 13: case 14:
    case 15: case 16: case 17: case 18: case 19: case 20: case 21:
    case 24: case 25: case 26: case 27: case 28:
        break;
    }
}

#endif
