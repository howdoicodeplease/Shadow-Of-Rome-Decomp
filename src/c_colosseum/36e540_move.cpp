// Recovered from c_colosseum.cpp: move at 0x36e540, 1032 bytes.
// classCOLOSSEUM::move

#ifndef RECOVERED_MOVE_CPP
#define RECOVERED_MOVE_CPP

// Recovered from c_colosseum.cpp: move at 0x36e540, 1032 bytes.
// classCOLOSSEUM::move: runs an arena match. Plays the start demo, runs the
// match program until it gives a result, waits for the thrown items to
// settle, checks the crowd result, then plays the winner or loser demo and
// returns the result once it is over.

#ifndef RECOVERED_COLOSSEUM_MOVE_CPP
#define RECOVERED_COLOSSEUM_MOVE_CPP

class classCHARACTER;
class classCOLOSSEUM;
class classSALVO_CHECK;
class classSAVEDATA;
class classTEX_ANM;

typedef int (*COLOSSEUM_PROG)(classCOLOSSEUM *);

class classAUDIENCE {
public:
    unsigned char _pad_0[0xc50];
    unsigned char mCheer_flag;      // +0xc50
    unsigned char _pad_c51[0xc98 - 0xc51];
    int mCheer_now;                 // +0xc98
    int mCheer_max;                 // +0xc9c
    unsigned char _pad_ca0[0x5138 - 0xca0];
    int mSalvo_limit;               // +0x5138

    void cheer_set(unsigned char flag)
    {
        mCheer_flag = flag;
        mCheer_now = mCheer_flag * mCheer_max / 4;
    }
};

class classPLAYER {
public:
    unsigned char _pad_0[0x382];
    short m382;                     // +0x382
    unsigned char _pad_384[0x4cd - 0x384];
    signed char mMuteki_flag;       // +0x4cd
    unsigned char _pad_4ce[0x6c3 - 0x4ce];
    unsigned char m6c3;             // +0x6c3
};

class classSYSTEM {
public:
    unsigned char _p[0x28];
    unsigned int mSystem_flg;
    unsigned int mStatus_flg;
    unsigned int mStop_flg[5];
};

class classCOLOSSEUM {
public:
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    int mFree0;
    int mFree1;
    int mFree2;
    int mFree3;
    short mTimer0;
    short mTimer1;
    signed char mStart_demo_type;   // +0x18
    signed char mEnd_demo_type;     // +0x19
    signed char mEnd_req_flag;      // +0x1a
    signed char mColosseum_game_flag; // +0x1b
    COLOSSEUM_PROG mpProg_adr;      // +0x1c
    classCHARACTER *mpTarget;       // +0x20
    unsigned char mBattle_demo_type; // +0x24
    signed char mBattle_ctrl_type;  // +0x25
    signed char mBattle_result;     // +0x26
    signed char reserved1[1];
    COLOSSEUM_PROG mpBattle_ctrl_prog_adr; // +0x28
    signed char mBattle_ctrl_free[64];

    int move(int flag);
};

extern COLOSSEUM_PROG DAT_004730f0[];
extern classPLAYER *DAT_004e6e60;
extern classSYSTEM System;
extern classAUDIENCE DAT_004fe920;
extern unsigned char DAT_004c8a58;
extern unsigned short DAT_004be2e8;
extern int DAT_0055fd00;
extern int DAT_00551c00;
extern int DAT_00550100;

extern "C" int salvo_stack_check(classSALVO_CHECK *);
extern "C" int salvo_area_check(classAUDIENCE *, unsigned short, unsigned char);
extern "C" void gain_career(classSAVEDATA *, int, int);
extern "C" int pl_winner_demo(classCOLOSSEUM *);
extern "C" int pl_loser_demo(classCOLOSSEUM *);
extern "C" void FUN_001fca30(classAUDIENCE *);
extern "C" void FUN_002e8280(classTEX_ANM *);

int classCOLOSSEUM::move(int flag)
{
    classPLAYER *pPl;
    int ret;

    pPl = DAT_004e6e60;
    if (System.mStatus_flg & 0x40000000) {
        return 0;
    }
    switch (mRno0) {
    case 0:
        mColosseum_game_flag = 0;
        if (!mStart_demo_type || !DAT_004730f0[mStart_demo_type]) {
            mRno0 = 10;
            break;
        }
        mRno0++;
    case 1:
        System.mStatus_flg |= 4;
        mBattle_demo_type = mStart_demo_type;
        if (DAT_004730f0[mStart_demo_type](this)) {
            System.mStatus_flg &= ~4;
            DAT_004fe920.cheer_set(1);
            mRno0 = 10;
        }
        break;
    case 10:
        DAT_004c8a58 = 1;
        mRno0++;
    case 11:
        mColosseum_game_flag = 1;
        if (pPl->m382 >= 0 && mpProg_adr && (ret = mpProg_adr(this))) {
            mBattle_result = ret;
            mRno0 = 12;
            DAT_004c8a58 = 0;
        }
        if (mpBattle_ctrl_prog_adr) {
            mpBattle_ctrl_prog_adr(this);
        }
        break;
    case 12:
        System.mSystem_flg |= 0x400;
        pPl->mMuteki_flag = 1;
        if (salvo_stack_check((classSALVO_CHECK *)&DAT_0055fd00) ? 0 : -1) {
            DAT_004c8a58 = 0;
            mRno0 = 13;
        }
        break;
    case 13:
        ret = salvo_area_check(&DAT_004fe920, DAT_004be2e8, 1);
        if (ret && DAT_004fe920.mSalvo_limit < ret) {
            mBattle_result = -1;
        }
        if (mBattle_result == 1 && !pPl->m6c3) {
            gain_career((classSAVEDATA *)&DAT_00551c00, 17, 1);
        }
        if (!mEnd_demo_type) {
            mRno0 = 20;
            break;
        }
        if (mBattle_result == 1) {
            mRno0 = 15;
        }
        if (mBattle_result == -1) {
            mRno0 = 16;
        }
        break;
    case 15:
        mBattle_result = 1;
        mColosseum_game_flag = 0;
        mBattle_demo_type = mEnd_demo_type | 0x80;
        System.mStatus_flg |= 4;
        if (pl_winner_demo(this)) {
            mRno0 = 20;
        }
        break;
    case 16:
        mBattle_result = -1;
        mColosseum_game_flag = 0;
        mBattle_demo_type = mEnd_demo_type | 0x80;
        System.mStatus_flg |= 4;
        if (pl_loser_demo(this)) {
            mRno0 = 20;
        }
        break;
    case 20:
        mColosseum_game_flag = 0;
        System.mStatus_flg &= ~4;
        return mBattle_result;
    }
    if (!(flag & 1)) {
        FUN_001fca30(&DAT_004fe920);
    }
    FUN_002e8280((classTEX_ANM *)&DAT_00550100);
    return 0;
}

#endif

#endif
