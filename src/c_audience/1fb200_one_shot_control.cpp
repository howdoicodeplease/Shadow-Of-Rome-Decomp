// Recovered from c_audience.cpp: one_shot_control at 0x1fb200, 1264 bytes.
// Fable clean C

#ifndef RECOVERED_ONE_SHOT_CONTROL_CPP
#define RECOVERED_ONE_SHOT_CONTROL_CPP

struct AUD_ONE_SHOT_SET_TBL {
    int mType;                      // +0x0
    int mPts;                       // +0x4
    unsigned long mSe;              // +0x8
};

struct AUD_ONE_SHOT_RND_SET_TBL {
    unsigned char mType;            // +0x0
    unsigned char mLevel;           // +0x1
    short mTime;                    // +0x2
    unsigned int mRate;             // +0x4
    unsigned long mSe;              // +0x8
};

struct CAMERA {
    float mPos[4];                  // +0x0
};

class classAUDIENCE {
public:
    unsigned char _pad_0[0xc38];
    AUD_ONE_SHOT_SET_TBL *mpSet_tbl;        // +0xc38
    AUD_ONE_SHOT_RND_SET_TBL *mpRnd_tbl;    // +0xc3c
    unsigned char _pad_c40[0x10];
    unsigned char mLevel;                   // +0xc50
    unsigned char _pad_c51[0x2];
    unsigned char mFlag;                    // +0xc53
    unsigned char _pad_c54[0x30];
    int mPts;                               // +0xc84
    unsigned char _pad_c88[0x45];
    unsigned char mRnd_flag;                // +0xccd
    short mRnd_timer;                       // +0xcce
    unsigned long mRnd_se;                  // +0xcd0

    int one_shot_control(void);
    int one_shot_control_lvx(unsigned int level);
};

extern unsigned int DAT_004ec270;
extern CAMERA Camera;
extern float sinTbl[];

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)
static inline float SIN(short d) { return sinTbl[d & 0xfff]; }
static inline float COS(short d) { return sinTbl[(d + 1024) & 0xfff]; }

#define AUD_POS_SET(pos) \
    (pos)[0] = Camera.mPos[0] + -40.0f * SIN(RAND_STEP() & 0xfff) * COS(0); \
    (pos)[2] = Camera.mPos[2] + -40.0f * COS(RAND_STEP() & 0xfff) * COS(0); \
    (pos)[1] = Camera.mPos[1] + -40.0f * SIN(0); \
    (pos)[3] = 1.0f

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg, signed char Par0, unsigned char Par1);

static inline void aud_se_call(unsigned int se, classAUDIENCE *p)
{
    float pos[4];

    AUD_POS_SET(pos);
    se_call(se, (unsigned int)p, pos, 0, 0, 0);
}

int classAUDIENCE::one_shot_control(void)
{
    AUD_ONE_SHOT_SET_TBL *pSt;
    AUD_ONE_SHOT_RND_SET_TBL *pSr;
    int ret;

    pSt = mpSet_tbl;
    pSr = mpRnd_tbl;
    ret = one_shot_control_lvx(mLevel);
    if (mpSet_tbl && ret == 0 && pSt->mType) {
        do {
            if (mPts >= pSt->mPts) {
                if (pSt->mSe) {
                    float pos[4];
                    AUD_POS_SET(pos);
                    se_call(pSt->mSe, (unsigned int)this, pos, 0, 0, 0);
                    ret = -1;
                }
                break;
            }
        } while ((++pSt)->mType);
    }
    if (mRnd_flag) {
        if (mRnd_timer-- < 0) {
            mRnd_flag = 0;
            if (mRnd_se) {
                float pos[4];
                AUD_POS_SET(pos);
                se_call(mRnd_se, (unsigned int)this, pos, 0, 0, 0);
                mRnd_se = 0;
                ret = -1;
            }
        }
    } else if (mpRnd_tbl) {
        if (ret) {
            if (mRnd_timer > 0) {
                mRnd_timer--;
            } else {
                for (; pSr->mType; pSr++) {
                    if (pSr->mType == 1 && pSr->mLevel == mLevel + 1) {
                        mRnd_timer = pSr->mTime;
                        if (pSr->mRate > (RAND_STEP() & 0x1f)) {
                            mRnd_flag = 1;
                            mRnd_se = pSr->mSe;
                            break;
                        }
                    }
                }
            }
        } else {
            if (mRnd_timer > 0) {
                mRnd_timer--;
            } else {
                for (; pSr->mType; pSr++) {
                    if (pSr->mType == 2 && pSr->mLevel == mLevel + 1) {
                        mRnd_timer = pSr->mTime;
                        if (pSr->mRate > (RAND_STEP() & 0x1f)) {
                            mRnd_flag = 1;
                            mRnd_se = pSr->mSe;
                            break;
                        }
                    }
                }
            }
        }
    }
    if (mFlag & 0x40) {
        ret = -1;
        se_call(0x10000c00, 0, 0, 0, 0, 0);
    } else if (mFlag & 0x10) {
        ret = -1;
        se_call(0x1c000c00, 0, 0, 0, 0, 0);
    }
    return ret;
}

#endif
