// Recovered from com_attack.cpp: Com_attack_raise at 0x1dc280, 612 bytes.
// group3 clean C

#ifndef RECOVERED_COM_ATTACK_RAISE_CPP
#define RECOVERED_COM_ATTACK_RAISE_CPP

// Com_attack_raise at 0x1dc280, 612 bytes (com_attack.cpp).
// Raises a downed character: picks the motion from the facing difference,
// turns towards the target for the first frames.

class classWEAPON;

class classMOTION_SPLINE {
public:
    unsigned int frame_no_get(unsigned int no);
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int motion, unsigned int attr);
};

class classCHARACTER {
public:
    unsigned char _pad_0[1];
    unsigned char m1;                      // +0x1
    unsigned char _pad_2[0x20 - 2];
    unsigned long mCondition;              // +0x20
    unsigned char _pad_28[0x90 - 0x28];
    float mPos[4];                         // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                          // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion_spline;   // +0x21c
    unsigned char _pad_220[0x484 - 0x220];
    classCHARACTER *mpRaise;               // +0x484
    unsigned char _pad_488[0x490 - 0x488];
    unsigned int m490;                     // +0x490
    unsigned char _pad_494[0x4c4 - 0x494];
    unsigned int m4c4;                     // +0x4c4
    unsigned char _pad_4c8[0x4e3 - 0x4c8];
    unsigned char m4e3;                    // +0x4e3
    unsigned char _pad_4e4[0x510 - 0x4e4];
    float mMotion_rate;                    // +0x510
    classCHARACTER *mpTarget;              // +0x514
    unsigned char _pad_518[0x51c - 0x518];
    classWEAPON *mWep;                     // +0x51c
    classWEAPON *mWep2;                    // +0x520
    unsigned char _pad_524[0x620 - 0x524];
    signed char m620;                      // +0x620
    signed char m621;                      // +0x621
    short m622;                            // +0x622
    signed char mCom_attack_rno0;          // +0x624
    unsigned char _pad_625[0x64c - 0x625];
    signed char mCom_attack_combo_count;   // +0x64c
    signed char mCom_attack_combo_count_old; // +0x64d
    unsigned char _pad_64e[1];
    signed char m64f;                      // +0x64f
    signed char m650;                      // +0x650
    unsigned char _pad_651_[0x665 - 0x651];
    signed char m665;                      // +0x665
    unsigned char _pad_666[0x6b0 - 0x666];
    float m6b0;                            // +0x6b0
    unsigned char _pad_6b4[0x6bc - 0x6b4];
    short m6bc;                            // +0x6bc
    unsigned char _pad_6be[0x6cc - 0x6be];
    unsigned int m6cc;                     // +0x6cc

    void com_wep_ex_motion_set(int no, int mode);
    void com_attack_param_init(int type, int no);
    void com_attack_param_set();
    void com_motion_rate_set(float rate, unsigned int mode);
};

int Dir_diff_get(int dir0, int dir1);
short Dir_get(float x0, float z0, float x1, float z1);
void Dir_move(short *dir, short target, short speed);

#define ABS(x) (((x) < 0) ? -(x) : (x))
#define FABS(x) (((x) < 0.0f) ? -(x) : (x))

int Com_attack_raise(classCHARACTER *pCom)
{
    classCHARACTER *pTgt = pCom->mpRaise;

    switch (pCom->mCom_attack_rno0) {
    case 0:
        pCom->mCondition |= 0x80000000UL;
        pCom->com_wep_ex_motion_set(0, 0);
        if ((pTgt->m665 == 0 && ABS(Dir_diff_get(pCom->mDir_y, pCom->mpRaise->mDir_y)) < 1024) ||
            (pTgt->m665 == 1 && ABS(Dir_diff_get(pCom->mDir_y, pCom->mpRaise->mDir_y)) > 1024)) {
            pCom->mpMotion_spline->set(1472, 64);
        } else {
            pCom->mpMotion_spline->set(1459, 64);
        }
        pCom->mCom_attack_rno0++;
    case 1:
        if (pCom->mpMotion_spline->frame_no_get(0) < 16) {
            Dir_move(&pCom->mDir_y, Dir_get(pCom->mPos[0], pCom->mPos[2], pCom->mpRaise->mPos[0], pCom->mpRaise->mPos[2]), 128);
        } else {
            pCom->mCom_attack_rno0++;
        }
        break;
    case 2:
        if (pCom->mpMotion_spline->end_check(0)) {
            return 1;
        }
        break;
    }
    pCom->m490 = pCom->m4c4;
    if (FABS(pCom->mPos[1] - pTgt->mPos[1]) > 20.0f) {
        pCom->m490 |= 0x10000000;
    }
    pCom->mCondition |= 0x20001000000000UL;
    return 0;
}

#endif
