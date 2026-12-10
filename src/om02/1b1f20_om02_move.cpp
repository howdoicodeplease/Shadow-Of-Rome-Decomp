// Recovered from om02.cpp: om02_move at 0x1b1f20, 260 bytes.
// small thread: om02_move

#ifndef RECOVERED_OM02_MOVE_CPP
#define RECOVERED_OM02_MOVE_CPP

// om02_move  0x1b1f20  (260 bytes)  from om02.cpp
// Object 02 state machine: runs the current step and, when it reports
// done, moves on (0 -> 4 -> 1 -> 2 -> 3 -> 0) with the sub-step reset.

class classOM {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2; // +0x16
    unsigned char mRno3; // +0x17
    unsigned char mFree0; // +0x18
};

int om02_move00(classOM *pOm);
int om02_move01(classOM *pOm);
int om02_move02(classOM *pOm);
int om02_move03(classOM *pOm);
int om02_move04(classOM *pOm);

void om02_move(classOM *pOm)
{
    switch (pOm->mRno2) {
    case 0:
        if (om02_move00(pOm) == 1) {
            pOm->mRno2 = 4;
            pOm->mRno3 = 0;
        }
        break;
    case 1:
        if (om02_move01(pOm) == 1) {
            pOm->mRno2 = 2;
            pOm->mRno3 = 0;
        }
        break;
    case 2:
        if (om02_move02(pOm) == 1) {
            pOm->mRno2 = 3;
            pOm->mRno3 = 0;
        }
        break;
    case 3:
        if (om02_move03(pOm) == 1) {
            pOm->mRno2 = 0;
            pOm->mRno3 = 0;
        }
        break;
    case 4:
        if (om02_move04(pOm) == 1) {
            pOm->mRno2 = 1;
            pOm->mRno3 = 0;
        }
        break;
    }
    pOm->mFree0 = 0;
}

#endif
