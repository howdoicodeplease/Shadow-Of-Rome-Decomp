// Recovered from c_colosseum.cpp: pl_loser_control at 0x36cab0, 364 bytes.
// pl_loser_control: switch with 1->2 fallthrough

#ifndef RECOVERED_PL_LOSER_CONTROL_CPP
#define RECOVERED_PL_LOSER_CONTROL_CPP

// pl_loser_control (0x36cab0): the player as the loser of a match. Drops
// the held weapon, plays the defeat motion and stays invincible for 120
// frames while the crowd jeers every 32 frames, then plays the collapse
// motion and stays down (invincible, out-of-play condition bit).

class classCHARACTER;
class classOBJ_MODEL;
class classAUDIENCE {
public:
    int cheer_cnt_add(int, int, int, unsigned char);
};
class classWEAPON {
public:
    int throw_param_set(int, classOBJ_MODEL *);
};

class MOTION {
public:
    virtual void f0(void);
    virtual void f1(void);
    virtual void set(int, int);    // vtable +0x10
};

class classPLAYER {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;            // +0x16
    unsigned char _pad_17[0x20 - 0x17];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x21c - 0x28];
    MOTION * mpMotion;              // +0x21c
    unsigned char _pad_220[0x4cd - 0x220];
    signed char mMuteki_flag;       // +0x4cd
    unsigned char _pad_4ce[0x51c - 0x4ce];
    classWEAPON * mpWeapon[13];     // +0x51c
};

extern int DAT_004b1eb0 __attribute__((section(".sdata")));
extern classAUDIENCE DAT_004fe920;

extern "C" int com_wep_ex_motion_calc(classCHARACTER *, int);
extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);

int pl_loser_control(classPLAYER * pPl)
{
    switch (pPl->mRno2) {
    case 0:
        pPl->mRno2++;
        if (pPl->mpWeapon[0]) {
            pPl->mpWeapon[0]->throw_param_set(-1, 0);
        }
        break;
    case 1:
        com_wep_ex_motion_set((classCHARACTER *)pPl, com_wep_ex_motion_calc((classCHARACTER *)pPl, 1), 0);
        pPl->mpMotion->set(0x2830, 64);
        pPl->mRno2++;
        DAT_004b1eb0 = 120;
    case 2:
        pPl->mMuteki_flag = 1;
        if (DAT_004b1eb0-- < 0) {
            com_wep_ex_motion_set((classCHARACTER *)pPl, com_wep_ex_motion_calc((classCHARACTER *)pPl, 1), 0);
            pPl->mpMotion->set(0x100014ca, 64);
            pPl->mRno2++;
        } else if (!(DAT_004b1eb0 & 0x1f)) {
            DAT_004fe920.cheer_cnt_add(-1, 0, 0, 0x44);
        }
        break;
    case 3:
        pPl->mMuteki_flag = 1;
        pPl->mCondition |= 0x2000000;
        break;
    }
    return 0;
}

#endif
