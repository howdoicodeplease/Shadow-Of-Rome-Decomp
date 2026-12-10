// Recovered from c_cockpit.cpp: move00_normal_gauge at 0x211b60, 1156 bytes.
// RGBA written alpha-first: (c*6)<<24 | c<<16 | c<<8 | c*8

#ifndef RECOVERED_MOVE00_NORMAL_GAUGE_CPP
#define RECOVERED_MOVE00_NORMAL_GAUGE_CPP

// classGAUGE::move00_normal_gauge at 0x211b60 (c_cockpit.cpp).

class classWORK_MAN;

class classPLAYER {
public:
    unsigned char _pad_0[2];
    unsigned char mId;             // +0x2
};

class classGAUGE {
public:
    unsigned char _pad_0[0x10];
    int mOrg;                      // +0x10
    int mCur;                      // +0x14
    int mMax;                      // +0x18
    unsigned char _pad_1c[0x7b - 0x1c];
    unsigned char mLife_timer;     // +0x7b
    int mDmg_check;                // +0x7c
    unsigned int mWarn_rgb;        // +0x80
    unsigned char mWarn_cnt;       // +0x84
    unsigned int move00_normal_gauge(int Org);
};

extern classWORK_MAN DAT_004e69e0;
struct CKP_WORK {
    unsigned char _pad_0[0x43e3];
    unsigned char lap_flag[30];    // +0x43e3
};
extern CKP_WORK DAT_004ff610;
extern unsigned short DAT_004be2e8;
extern short DAT_004be2e0;
extern unsigned char DAT_004be2f8;
extern unsigned char DAT_004be2f9;
extern short DAT_005039f0;
extern unsigned char DAT_005039f2;
extern unsigned char DAT_00503a10;
extern unsigned int DAT_00552238;
extern unsigned int DAT_004ea16c;
extern unsigned int DAT_004ea170;

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);

#define LAP_FLAG(i) DAT_004ff610.lap_flag[i]

static inline void org_set(classGAUGE * pGauge, int Org)
{
    pGauge->mOrg = Org;
    if (pGauge->mOrg < 0) {
        pGauge->mOrg = 0;
    } else if (pGauge->mOrg == 0) {
        pGauge->mOrg = 1;
    }
}

static inline int dec_step_get(void)
{
    classPLAYER * pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);

    if (!pPl) {
        return 16;
    }
    switch (pPl->mId & 0xf0) {
    case 0:
        return 11;
    case 16:
        return 3;
    }
    return 10;
}

unsigned int classGAUGE::move00_normal_gauge(int Org)
{
    classPLAYER * pPl;
    unsigned char i;
    unsigned char cnt;

    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    org_set(this, Org);
    mOrg = Org;
    if (Org < 0) {
        mOrg = 0;
    }
    if (mDmg_check != mOrg) {
        if (mCur == mDmg_check) {
            mLife_timer = 60;
        }
        mDmg_check = mOrg;
    }
    if (mCur < mOrg) {
        mCur += dec_step_get();
        if (mOrg < mCur) {
            mCur = mOrg;
        }
    } else if (mCur > mOrg) {
        if (mLife_timer == 0) {
            mCur -= 4;
            if (mCur < mOrg) {
                mCur = mOrg;
            }
        } else {
            mLife_timer--;
        }
    }
    if (mOrg < mMax / 6) {
        mWarn_rgb = ((mWarn_cnt * 6) << 24) | (mWarn_cnt << 16) | (mWarn_cnt << 8) | (mWarn_cnt * 8);
        mWarn_cnt = (mWarn_cnt + 1) & 0xf;
    }
    if ((pPl->mId & 0xf0) == 16 && DAT_004be2e8 == 181
        && DAT_004be2e0 >= 4 && DAT_004be2e0 < 11) {
        if (DAT_004be2e0 != DAT_005039f2) {
            for (i = 0; i < 30; i++) {
                LAP_FLAG(i) = 0;
            }
            DAT_005039f0 = 1800;
        }
        cnt = 0;
        for (i = 0; i < 29; i++) {
            LAP_FLAG(i) = LAP_FLAG(i + 1);
            if (LAP_FLAG(i) == 1) {
                cnt++;
            }
        }
        DAT_00503a10 = (DAT_00552238 & 2) >> 1;
        if (cnt == 29 && DAT_00503a10 == 1) {
            if (!(DAT_004ea170 & 0x8000)) {
                DAT_005039f0--;
                if (DAT_005039f0 < 0) {
                    for (i = 0; i < 30; i++) {
                        LAP_FLAG(i) = 0;
                    }
                    DAT_004ea16c |= 0x800;
                    DAT_005039f0 = 1800;
                    DAT_004be2f8 = 2;
                    DAT_004be2f9 = 3;
                    DAT_00552238 &= ~2;
                }
            }
        } else {
            DAT_005039f0 = 1800;
        }
        DAT_005039f2 = DAT_004be2e0;
    }
    return 0;
}

#endif
