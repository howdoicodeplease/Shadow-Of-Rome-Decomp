// Recovered from area0c9.cpp: area0c9_ship_main at 0x3ddfa0, 248 bytes.
// area0c9_ship_main

#ifndef RECOVERED_AREA0C9_SHIP_MAIN_CPP
#define RECOVERED_AREA0C9_SHIP_MAIN_CPP

// area0c9_ship_main at 0x3ddfa0 (248 bytes, area0c9.cpp).

struct AREA0C9_SHIP {
    unsigned char _pad_0[0x34];
    float mY;                  // +0x34
    unsigned char _pad_38[0x44 - 0x38];
    float mY_target;           // +0x44
    unsigned char _pad_48[0x54 - 0x48];
    float mSpd;                // +0x54
    unsigned char _pad_58[0x70 - 0x58];
};

struct AREA0C9_HEAP {
    AREA0C9_SHIP mShip[3];
};

struct AREA0C9_WORK {
    AREA0C9_HEAP * pHeap;      // +0x0
    unsigned char mMode;       // +0x4
    unsigned char _pad_5[3];
    short mTimer;              // +0x8
    unsigned char _pad_a[6];
    unsigned int mFlag;        // +0x10
};

class classAREA {
public:
    unsigned char _pad_0[16];
    AREA0C9_WORK mWork;        // +0x10
};

extern "C" void area0c9_update_matrix(AREA0C9_HEAP *);

void area0c9_ship_main(classAREA * pArea)
{
    AREA0C9_WORK * pw;
    AREA0C9_SHIP * ps;
    int i;

    pw = &pArea->mWork;
    if (pw->mMode == 0)
        return;
    if (pw->mMode == 1) {
        for (i = 0; i < 3; i++) {
            if (pw->mFlag & (1 << i)) {
                ps = &pw->pHeap->mShip[i];
                if (!(ps->mY < ps->mY_target))
                    ps->mSpd -= 0.04f;
                else
                    ps->mSpd += 0.04f;
                ps->mY += ps->mSpd;
            } else if (i * 25 < pw->mTimer) {
                pw->mFlag |= 1 << i;
            }
        }
    }
    area0c9_update_matrix(pw->pHeap);
    pw->mTimer++;
}

#endif
