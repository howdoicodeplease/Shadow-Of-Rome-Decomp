// Recovered from pl_common.cpp: Pl_move_run at 0x164700, 652 bytes.
// group3 clean C

#ifndef RECOVERED_PL_MOVE_RUN_CPP
#define RECOVERED_PL_MOVE_RUN_CPP

// Pl_move_run at 0x164700, 652 bytes (pl_common.cpp).
// The player's run: starts the run motion for the stance, then steers the
// facing towards the stick direction, eased by the turn size.

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int motion, unsigned int attr);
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
    unsigned char _pad_4cb[0x5d8 - 0x4cb];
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

int Pl_move_run(classPLAYER *pPl)
{
    unsigned int flag;
    unsigned int mot;

    DAT_005233a4 = 1;
    switch (pPl->mRno0) {
    case 0:
        if (pPl->m17 == 0) {
            if (pPl->m4ca != 0) {
                pPl->com_wep_ex_motion_set(pPl->com_wep_ex_motion_calc(0), 0);
                mot = 206;
                flag = 16;
                pPl->mRno0 += 2;
            } else {
                switch (pPl->m448 & 0xc0) {
                default:
                    pPl->com_wep_ex_motion_set(pPl->com_wep_ex_motion_calc(1), 0);
                    break;
                case 0x80:
                    pPl->com_wep_ex_motion_set(4, 234);
                    break;
                }
                mot = 2;
                flag = 8;
                pPl->mRno0++;
            }
        } else {
            pPl->com_wep_ex_motion_set(pPl->com_wep_ex_motion_calc(0), 0);
            if (pPl->m4ca != 0) {
                mot = 207;
                flag = 16;
                pPl->mRno0 += 2;
            } else {
                mot = 16;
                flag = 8;
                pPl->mRno0++;
            }
        }
        pPl->mpMotion_spline->set(mot | 0xa00, 64);
        break;
    case 1:
        flag = 8;
        break;
    case 2:
        flag = 16;
        break;
    }
    if (pPl->m17 == 0) {
        if (pPl->m5d8 == 0) {
            Dir_move(&pPl->mDir_y, pPl->m6bc, 128);
        } else {
            Dir_move(&pPl->mDir_y, pPl->m6bc, ABS(Dir_diff_get(pPl->mDir_y, pPl->m6bc) / 48));
        }
    }
    pPl->mCondition |= flag;
    return 0;
}

#endif
