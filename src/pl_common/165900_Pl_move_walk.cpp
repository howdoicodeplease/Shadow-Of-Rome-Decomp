// Recovered from pl_common.cpp: Pl_move_walk at 0x165900, 536 bytes.
// tooling clean C

#ifndef RECOVERED_PL_MOVE_WALK_CPP
#define RECOVERED_PL_MOVE_WALK_CPP

// Pl_move_walk at 0x165900 (pl_common.cpp): the player walking. Same shape
// as Pl_move_run: the first frame picks the walk motion (carry, armed with
// a two-handed weapon), then the body turns toward the stick direction.

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int motion, unsigned int attr);
};

class classWEAPON {
public:
    unsigned char _pad_0[0x4e8];
    unsigned long mAttr;                   // +0x4e8
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno0;                   // +0x16
    unsigned char m17;                     // +0x17
    unsigned char _pad_18[0x20 - 0x18];
    unsigned long mCondition;              // +0x20
    unsigned char _pad_28[0xb2 - 0x28];
    short mDir_y;                          // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion_spline;   // +0x21c
    unsigned char _pad_220[0x448 - 0x220];
    unsigned long m448;                    // +0x448
    unsigned char _pad_450[0x4ca - 0x450];
    signed char m4ca;                      // +0x4ca
    unsigned char _pad_4cb[0x51c - 0x4cb];
    classWEAPON *mpWeapon;                 // +0x51c
    unsigned char _pad_520[0x5d8 - 0x520];
    unsigned char m5d8;                    // +0x5d8
    unsigned char _pad_5d9[0x6bc - 0x5d9];
    short m6bc;                            // +0x6bc

    int com_wep_ex_motion_calc(int no);
    void com_wep_ex_motion_set(int no, int mode);
};

class classPLAYER : public classCHARACTER {
};

extern int DAT_005233a4;

int Dir_diff_get(int dir0, int dir1);
void Dir_move(short *dir, short target, short speed);

#define ABS(x) (((x) < 0) ? -(x) : (x))

unsigned int Pl_move_walk(classPLAYER *pPl)
{
    unsigned int motion0;
    unsigned int attr0;

    DAT_005233a4 = 1;
    switch (pPl->mRno0) {
    case 0:
        if (pPl->m17 == 0) {
            switch (pPl->m448 & 0xc0) {
            default:
                pPl->com_wep_ex_motion_set(pPl->com_wep_ex_motion_calc(0), 0);
                if (pPl->m4ca != 0) {
                    motion0 = 205;
                } else {
                    motion0 = 1;
                }
                break;
            case 0x80:
                pPl->com_wep_ex_motion_set(4, 234);
                if (pPl->mpWeapon && (pPl->mpWeapon->mAttr & 0x40000000000000UL)) {
                    motion0 = 57;
                } else {
                    motion0 = 1;
                }
                break;
            }
            attr0 = 64;
            pPl->mRno0++;
        } else {
            pPl->com_wep_ex_motion_set(pPl->com_wep_ex_motion_calc(0), 0);
            if (pPl->m4ca != 0) {
                motion0 = 205;
            } else {
                motion0 = 1;
            }
            attr0 = 192;
            pPl->mRno0 += 2;
        }
        pPl->mpMotion_spline->set(motion0 | 0xa00, attr0);
        break;
    case 1:
        if (pPl->m5d8 == 0) {
            Dir_move(&pPl->mDir_y, pPl->m6bc, 64);
        } else {
            Dir_move(&pPl->mDir_y, pPl->m6bc, ABS(Dir_diff_get(pPl->mDir_y, pPl->m6bc) / 64));
        }
        break;
    case 2:
        break;
    }
    pPl->mCondition |= 2;
    return 0;
}

#endif
