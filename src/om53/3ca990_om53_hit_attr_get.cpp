// Recovered from om53.cpp: om53_hit_attr_get at 0x3ca990, 224 bytes.
// group1 clean C

#ifndef RECOVERED_OM53_HIT_ATTR_GET_CPP
#define RECOVERED_OM53_HIT_ATTR_GET_CPP

// Recovered from om53.cpp: om53_hit_attr_get at 0x3ca990, 224 bytes.
// Once per object: takes the hit attribute from the character holding it
// (or that character's rider): 1 when idle, 2 for team 2, else 3.

struct OM_CHAR {
    unsigned char m0;
    unsigned char mState;           // +0x001
    unsigned char _pad_2[0x388 - 0x2];
    OM_CHAR *mpRide;                // +0x388
    unsigned char _pad_38c[0x450 - 0x38c];
    unsigned char mTeam;            // +0x450
};

struct OM_FREE {
    unsigned char _pad_0[0xd];
    unsigned char mHit_attr;        // +0x0d
};

class classOM {
public:
    unsigned char _pad_0[0x478];
    OM_CHAR *mpChar;                // +0x478
    unsigned char _pad_47c[0x780 - 0x47c];
    OM_FREE mFree;                  // +0x780
};

void om53_hit_attr_get(classOM *pOm)
{
    OM_FREE *pFree = &pOm->mFree;
    OM_CHAR *pChar;

    if (pFree->mHit_attr != 0) {
        return;
    }
    pChar = pOm->mpChar;
    switch (pChar->mState) {
    case 0:
        pFree->mHit_attr = 1;
        break;
    case 2:
    case 1:
        if (pChar->mTeam == 2) {
            pFree->mHit_attr = 2;
        } else {
            pFree->mHit_attr = 3;
        }
        break;
    case 4:
        pChar = pChar->mpRide;
        if (pChar == 0) {
            break;
        }
        switch (pChar->mState) {
        case 0:
            pFree->mHit_attr = 1;
            break;
        case 2:
        case 1:
            if (pChar->mTeam == 2) {
                pFree->mHit_attr = 2;
            } else {
                pFree->mHit_attr = 3;
            }
            break;
        }
        break;
    }
}

#endif
