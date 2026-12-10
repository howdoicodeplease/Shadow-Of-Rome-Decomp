// Recovered from c_sndsys.cpp: init at 0x22cf90, 1572 bytes.
// classSNDSYS::init: sound system set-up by mode

// init at 0x22cf90, 1572 bytes.
// classSNDSYS::init: sound system set-up by mode. 0 = power-on defaults,
// 1 = buffers and reverb at boot, 2 = listener back to the saved mode,
// 3/4 = area start (reverb depth by area, volume, clear the sound works),
// 5 = clear the request works, 6 = drop the area's sound data slots.

#ifndef RECOVERED_INIT_CPP
#define RECOVERED_INIT_CPP

// One loaded sound data slot.
struct SND_SLOT {
    unsigned char _pad_0[0x1c];
    union {
        int mId;                   // +0x1c
        struct {
            unsigned char mStat;   // +0x1c
            unsigned char _pad_1d[2];
            signed char mKind;     // +0x1f
        } b;
    };
    unsigned char _pad_20[4];
    int mSize;                     // +0x24
    unsigned char _pad_28[0x20];
};

struct SND_VOICE {
    unsigned char _pad_0[0x2c];
    unsigned char mFlag;           // +0x2c
    unsigned char _pad_2d[0x23];
};

struct SND_REQ {
    unsigned char m[64];
};

struct SND_BUF {
    unsigned char m[2048];
};

class classSNDSYS {
public:
    SND_SLOT mSlot[48];            // +0x0000
    SND_VOICE mVoice[64];          // +0x0d80
    unsigned char _pad_2180[0x2390 - 0x2180];
    SND_REQ mReq[48];              // +0x2390
    unsigned char _pad_2f90[0x40];
    SND_BUF *mpBuf[48];            // +0x2fd0
    unsigned char _pad_3090[0x10];
    void *mpWork[48];              // +0x30a0
    unsigned char _pad_3160[0x11];
    unsigned char m3171;           // +0x3171
    unsigned char mPl_flag0;       // +0x3172
    unsigned char _pad_3173[3];
    unsigned char mSlot_num;       // +0x3176
    unsigned char m3177;           // +0x3177
    unsigned char _pad_3178[4];
    int mUsed;                     // +0x317c
    int mFree;                     // +0x3180
    unsigned char _pad_3184[4];
    unsigned int m3188;            // +0x3188
    unsigned int m318c;            // +0x318c
    unsigned char _pad_3190[4];
    int m3194;                     // +0x3194
    void *mpTrans;                 // +0x3198
    int mTrans_size;               // +0x319c
    unsigned char _pad_31a0[0x10];
    void *m31b0;                   // +0x31b0
    unsigned char _pad_31b4[4];
    void *m31b8;                   // +0x31b8
    int m31bc;                     // +0x31bc
    unsigned char _pad_31c0[0xc];
    int m31cc;                     // +0x31cc
    int m31d0;                     // +0x31d0
    unsigned char _pad_31d4[0x2c];
    int m3200;                     // +0x3200
    unsigned char m3204;           // +0x3204
    unsigned char m3205;           // +0x3205
    unsigned char m3206;           // +0x3206
    unsigned char m3207;           // +0x3207
    unsigned char m3208;           // +0x3208
    unsigned char _pad_3209;
    short m320a;                   // +0x320a
    void init(unsigned int mode);
};

extern "C" {
void drv_init(classSNDSYS *);
void set_mastervol(classSNDSYS *, int, int, int);
void set_outputmode(classSNDSYS *, unsigned int);
void set_sevoicech(classSNDSYS *, unsigned int, unsigned int);
void set_se_object(classSNDSYS *, unsigned int);
void set_listening_pos(classSNDSYS *, unsigned char);
void set_effect(classSNDSYS *, unsigned int, unsigned int, unsigned int, unsigned int);
void set_dsp_condition(classSNDSYS *, unsigned int, unsigned int);
void FUN_00101130(int);
void *FUN_00117018(int);
int FUN_00121050(void);
void *FUN_00125d58(void *, int, unsigned int);
void secall_clear(unsigned char);
}

extern classSNDSYS DAT_00504cc0;
extern SND_BUF DAT_00507f00[];
extern unsigned char DAT_0051ff00[];
extern unsigned char DAT_004668c0[];
extern unsigned short DAT_004be2e8;
extern short DAT_004be2e0;
extern unsigned char DAT_0055140a;
extern unsigned char DAT_00507ec8;

void classSNDSYS::init(unsigned int mode)
{
    unsigned int cnt0;
    unsigned int rev_num;

    switch (mode) {
    case 0:
        drv_init(this);
        set_mastervol(this, 255, -1, -1);
        set_outputmode(this, 1);
        set_sevoicech(this, 0xffffff, 0xffffff);
        m3188 = 0xffff00;
        m318c = 0xffffff;
        set_se_object(this, 1);
        set_listening_pos(this, 128);
        m3194 = 0x41200000;
        m31cc = 0;
        m31d0 = 0;
        m3204 = 1;
        m31bc = 0;
        m3205 = 255;
        m3206 = 0;
        m3208 = 0;
        m3207 = 0;
        break;
    case 1:
        set_effect(this, 0, 0, 0, 0);
        FUN_00101130(0);
        FUN_00101130(0);
        set_effect(this, 1, 4, 0, 0);
        FUN_00101130(0);
        FUN_00101130(0);
        set_dsp_condition(this, 3072, 4047);
        for (cnt0 = 0; cnt0 < 48; cnt0++) {
            mpBuf[cnt0] = &DAT_00507f00[cnt0];
            mpWork[cnt0] = FUN_00117018(4608);
        }
        switch (FUN_00121050()) {
        case 20:
            mTrans_size = 16384;
            break;
        case 18:
            mTrans_size = 16384;
            break;
        default:
            mTrans_size = 16384;
            break;
        }
        mpTrans = FUN_00117018(mTrans_size);
        m31b8 = FUN_00117018(16384);
        mSlot_num = 7;
        mUsed = 7164;
        mFree = 0x38400;
        m31b0 = DAT_0051ff00;
        cnt0 = 48;
        do {
            cnt0--;
            mSlot[cnt0].b.mKind = -1;
            mSlot[cnt0].mId = -1;
        } while (cnt0);
        m3171 = 0;
        m3177 = 0;
        break;
    case 2:
        set_listening_pos(this, mPl_flag0);
        break;
    case 3:
        m31bc = 0;
        m3205 = 255;
        m3206 = 0;
        m3207 = 0;
    case 4:
        switch (DAT_004be2e8) {
        case 16:
        case 96:
        case 64:
        case 65:
        case 66:
        case 67:
        case 186:
        case 17:
        case 97:
        case 196:
            rev_num = 22;
            break;
        case 229:
        case 233:
        case 238:
        case 179:
        case 180:
        case 181:
        case 243:
            rev_num = 6;
            break;
        case 18:
        case 98:
            rev_num = 16;
            break;
        case 239:
        case 146:
        case 257:
        case 264:
        case 265:
        case 128:
        case 129:
        case 130:
        case 183:
        case 189:
            rev_num = 10;
            break;
        case 227:
            if (DAT_004be2e0 == 0) {
                rev_num = 10;
            } else {
                rev_num = 6;
            }
            break;
        case 19:
        case 99:
            rev_num = 8;
            break;
        default:
            rev_num = 0;
            break;
        }
        set_effect(this, 0, 0, 0, 0);
        FUN_00101130(0);
        FUN_00101130(0);
        set_effect(this, 1, 4, rev_num, rev_num);
        FUN_00101130(0);
        FUN_00101130(0);
        set_mastervol(&DAT_00504cc0, DAT_004668c0[DAT_0055140a], -1, -1);
        m320a = 0;
        if (DAT_00507ec8 == 0) {
            secall_clear(1);
            set_se_object(this, 1);
            cnt0 = 64;
            do {
                cnt0--;
                mVoice[cnt0].mFlag = 0;
            } while (cnt0);
            for (cnt0 = 0; cnt0 < 8; cnt0++) {
                FUN_00125d58(&mReq[cnt0], 0, sizeof(SND_REQ));
            }
            for (cnt0 = 24; cnt0 < 48; cnt0++) {
                FUN_00125d58(&mReq[cnt0], 0, sizeof(SND_REQ));
            }
            cnt0 = 7;
            do {
                mSlot[cnt0].b.mKind = -1;
                mSlot[cnt0].mId = -1;
                cnt0++;
            } while (cnt0 < 48);
            mSlot_num = 7;
            mUsed = 7164;
            mFree = 0x38400;
            m3200 = 0;
        }
        break;
    case 5:
        cnt0 = 48;
        do {
            cnt0--;
            FUN_00125d58(&mReq[cnt0], 0, sizeof(SND_REQ));
        } while (cnt0);
        break;
    case 6:
        for (cnt0 = 7; cnt0 < 48; cnt0++) {
            if (mSlot[cnt0].b.mStat == 2) {
                mSlot[cnt0].b.mKind = -1;
                mSlot[cnt0].mId = -1;
                mSlot_num--;
                mFree -= mSlot[cnt0].mSize << 8;
                mUsed += mSlot[cnt0].mSize;
            }
        }
        break;
    }
}

#endif
