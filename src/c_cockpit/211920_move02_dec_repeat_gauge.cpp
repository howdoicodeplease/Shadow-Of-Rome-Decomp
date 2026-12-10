// Recovered from c_cockpit.cpp: move02_dec_repeat_gauge at 0x211920, 288 bytes.
// move02_dec_repeat_gauge matched (group2)

#ifndef RECOVERED_MOVE02_DEC_REPEAT_GAUGE_CPP
#define RECOVERED_MOVE02_DEC_REPEAT_GAUGE_CPP

// classGAUGE::move02_dec_repeat_gauge at 0x211920 (c_cockpit.cpp).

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
    int mDisp;                     // +0x14
    unsigned int move02_dec_repeat_gauge(int Org);
};

extern classWORK_MAN DAT_004e69e0;

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);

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

unsigned int classGAUGE::move02_dec_repeat_gauge(int Org)
{
    org_set(this, Org);
    mOrg = Org;
    if (Org < 0) {
        mOrg = 0;
    }
    if (mDisp < mOrg) {
        mDisp = mOrg;
        return 1;
    }
    if (mOrg < mDisp) {
        mDisp -= dec_step_get();
        if (mDisp < mOrg) {
            mDisp = mOrg;
        }
        return 1;
    }
    return 0;
}

#endif
