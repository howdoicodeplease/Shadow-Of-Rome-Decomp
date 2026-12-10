// Recovered from om1a.cpp: om1a_move at 0x312070, 124 bytes.
// EE quadword copy through include/vu0.h

#ifndef RECOVERED_OM1A_MOVE_CPP
#define RECOVERED_OM1A_MOVE_CPP

#include "include/vu0.h"
class classOM { public: char pad[22]; unsigned char mRno2; char pad1[144-23]; sceVu0FVECTOR pos; char pad2[624-160]; short mTimer; };
void om1a_box_wait(classOM* pOm);
void om1a_box_explode(classOM* pOm);
void om1a_move(classOM* pOm)
{
    sceVu0FVECTOR pos;
    sceVu0CopyVector(pos, pOm->pos);
    switch ((unsigned char)pOm->mRno2) {
    case 0:
        om1a_box_wait(pOm);
        break;
    case 2:
        om1a_box_explode(pOm);
        break;
    }
    pOm->mTimer++;
}

#endif
