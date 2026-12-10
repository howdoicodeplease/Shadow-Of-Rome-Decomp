// Recovered from c_credit_task.cpp: move_main at 0x3f7e70, 1584 bytes.
// fable2 clean C

#ifndef RECOVERED_MOVE_MAIN_CPP
#define RECOVERED_MOVE_MAIN_CPP

// Recovered from c_credit_task.cpp: move_main at 0x3f7e70, 1584 bytes.
// classCREDIT_TASK::move_main: runs the staff roll. It starts a work for
// each credit line when its time comes, ends the roll when every line is
// gone (or on the skip button once the credits were seen), plays the closing
// voice, hands out the two rewards and then steps every live work.

#ifndef RECOVERED_CREDIT_MOVE_MAIN_CPP
#define RECOVERED_CREDIT_MOVE_MAIN_CPP

class classFADE_TASK {
public:
    int fade_in(unsigned short time, unsigned int a, unsigned int b, unsigned char c, unsigned int col);
    int fade_out(unsigned short time, unsigned int a, unsigned int b, unsigned char c, unsigned int col);
    unsigned int fade_check();
};

class classBGM_TASK {
public:
    int bgm_fade_ck_all();
    void bgm_play_start(unsigned char, unsigned char, unsigned short, float, unsigned short, char *);
    void bgm_play_end(unsigned char no, unsigned char type, float vol);
    void bgm_play_end_all(unsigned char no, float vol);
};

class classMESSAGE {
public:
    unsigned char _p0[0x4f12];
    short mFlag;                    // +0x4f12
    unsigned char _p1[0x4f6c - 0x4f14];
    int mReq;                       // +0x4f6c

    int queue(short no, unsigned char type, unsigned int flag);
};

class classSYSTEM {
public:
    unsigned char _p[0x28];
    unsigned int mSystem_flg;
    unsigned int mStatus_flg;
    unsigned int mStop_flg[5];
};

class classCONFIGDATA {
public:
    unsigned char mVersion;
    unsigned char mRegion;
    unsigned char mFreq_mode;       // +0x02
    unsigned char _pad_3[12];
    unsigned char mMess_type;       // +0x0f
    unsigned char _pad_10[8];
    unsigned int mCheat_flag[2];    // +0x18
    unsigned char _pad_20[0x650 - 0x20];
    unsigned int mCredit_2nd_flag;  // +0x650
};

struct CREDIT_DATA {
    short mTime;                    // +0x0
    unsigned char _pad_2[2];
    signed char mType;              // +0x4
    signed char mPos_no;            // +0x5
};

struct _CREDIT_WORK {
    signed char mUse;               // +0x00
    unsigned char mStep;            // +0x01
    unsigned char _pad_2;
    unsigned char mAlpha;           // +0x03
    short mX;                       // +0x04
    short mY;                       // +0x06
    unsigned char _pad_8[4];
    int mTimer;                     // +0x0c
    CREDIT_DATA *pData;             // +0x10
};

extern "C" void *FUN_00125d58(void *, int, unsigned int);

class classCREDIT_TASK {
public:
    unsigned char mRno0;            // +0x0
    unsigned char mRno1;            // +0x1
    unsigned char mRno2;            // +0x2
    unsigned char mRno3;            // +0x3
    unsigned char _pad_4[4];
    _CREDIT_WORK mWork[32];         // +0x8
    CREDIT_DATA *mpData;            // +0x288
    void *mpSpr;                    // +0x28c
    int mCount;                     // +0x290
    int mNext;                      // +0x294
    int mTimer;                     // +0x298
    short *mpVoice;                 // +0x29c

    int end_voice_move(void);
    void work_move00(_CREDIT_WORK *pCw);
    void work_move01(_CREDIT_WORK *pCw);
    void move_main(void);

    int work_count()
    {
        _CREDIT_WORK *pCw = mWork;
        int n = 0;
        int i;

        for (i = 0; i < 32; i++, pCw++) {
            if (pCw->mUse) {
                n++;
            }
        }
        return n;
    }
};

extern classFADE_TASK DAT_00503b40;
extern classBGM_TASK DAT_00555680;
extern classMESSAGE Message;
extern classSYSTEM System;
extern classCONFIGDATA Configdata;
extern unsigned int DAT_004bd31c;
extern unsigned int DAT_004ecd34;
extern unsigned short DAT_005528c4;
extern unsigned char DAT_004be304;

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg, signed char Par0, unsigned char Par1);

#define MESS_FLAG (Configdata.mMess_type ? 3 : 0)

void classCREDIT_TASK::move_main(void)
{
    _CREDIT_WORK *pNew;
    unsigned int trg;
    _CREDIT_WORK *pCw;
    int i;
    unsigned int bits;
    unsigned short n;

    trg = DAT_004bd31c;
    if ((System.mStop_flg[0] & 0x800000) && !Message.mFlag) {
        return;
    }
    switch (mRno2) {
    case 0:
        if (mCount >= mNext + mpData->mTime) {
            mNext = mCount;
            int j;

            // find a free work; the open-coded search is what matches
            pNew = mWork;
            for (j = 0; j < 32; j++, pNew++) {
                if (!pNew->mUse) {
                    FUN_00125d58(pNew, 0, sizeof(_CREDIT_WORK));
                    pNew->mUse = 1;
                    goto found;
                }
            }
            pNew = 0;
found:
            if (pNew) {
                pNew->pData = mpData;
            }
            mpData++;
            if (mpData->mTime < 0) {
                mRno2++;
            }
        }
    case 1:
        if (((Configdata.mCredit_2nd_flag & 1) && (trg & 0x40)) || (mRno2 == 1 && work_count() == 0)) {
            mRno2 = 2;
            mNext = mCount;
            DAT_00555680.bgm_play_end(0, 1, 0.5f);
            DAT_00503b40.fade_out(30, 0, 0, 0, 0xfffffd);
            DAT_00555680.bgm_play_end_all(0, 0.5f);
        }
        break;
    case 2:
        if (DAT_00555680.bgm_fade_ck_all()) {
            break;
        }
        if (DAT_00503b40.fade_check()) {
            break;
        }
        mRno2 = 3;
        mNext = mCount;
        FUN_00125d58(mWork, 0, sizeof(mWork));
        DAT_00503b40.fade_in(30, 0, 0, 0, 0xfffffd);
        break;
    case 3:
        if (DAT_00503b40.fade_check()) {
            break;
        }
        mRno2 = 4;
        mRno3 = 0;
        mNext = mCount;
        break;
    case 4:
        if (!((Configdata.mCredit_2nd_flag & 1) && (trg & 0x40))) {
            if (end_voice_move()) {
                break;
            }
        }
        if (Message.mFlag) {
            Message.mReq = 1;
        }
        mRno2 = 5;
        mRno3 = 0;
        mNext = mCount;
        Configdata.mCredit_2nd_flag |= 1;
        break;
    case 5:
        switch (mRno3) {
        case 0:
            mRno3++;
            if (Configdata.mCheat_flag[0] & 0x8000) {
                break;
            }
            n = 0;
            for (bits = DAT_005528c4; bits; bits = (unsigned short)(bits >> 1)) {
                if (bits & 1) {
                    n++;
                }
            }
            if (n != 16) {
                break;
            }
            Message.queue(692, MESS_FLAG, 0);
            Configdata.mCheat_flag[0] |= 0x8000;
            se_call(0x12000400, (unsigned int)this, 0, 0, 0, 0);
            break;
        case 1:
            if (Message.mFlag) {
                break;
            }
            mRno3++;
            if (DAT_004be304 != 1) {
                break;
            }
            if (Configdata.mCheat_flag[0] & 0x1000) {
                break;
            }
            Message.queue(694, MESS_FLAG, 0);
            Configdata.mCheat_flag[0] |= 0x1000;
            se_call(0x12000400, (unsigned int)this, 0, 0, 0, 0);
            break;
        case 2:
            if (Message.mFlag && !(trg & 0x40)) {
                break;
            }
            mRno2 = 6;
            mRno3 = 0;
            DAT_00503b40.fade_out(30, 0, 0, 0, 0xfffffd);
            break;
        }
        break;
    case 6:
        if (DAT_00503b40.fade_check()) {
            break;
        }
        mRno1 = 2;
        mRno2 = 0;
        break;
    }
    pCw = mWork;
    for (i = 0; i < 32; i++, pCw++) {
        if (pCw->mUse) {
            switch (pCw->pData->mType & 0xf0) {
            case 0:
                work_move00(pCw);
                break;
            case 0x10:
                work_move01(pCw);
                break;
            case 0x20:
                switch (pCw->mStep) {
                case 0:
                    pCw->mStep++;
                    DAT_00555680.bgm_play_start(0, 0, 268, 0.0f, 0xc800, 0);
                case 1:
                    if (pCw->mUse) {
                        pCw->mUse = 0;
                    }
                    break;
                }
                break;
            }
        }
    }
    mCount++;
    if (Configdata.mFreq_mode == 2 && !(DAT_004ecd34 % 5)) {
        mCount++;
    }
}

#endif

#endif
