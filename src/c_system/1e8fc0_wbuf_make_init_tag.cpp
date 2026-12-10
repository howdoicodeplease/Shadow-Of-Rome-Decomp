// Recovered from c_system.cpp: wbuf_make_init_tag at 0x1e8fc0, 780 bytes.

#ifndef RECOVERED_WBUF_MAKE_INIT_TAG_CPP
#define RECOVERED_WBUF_MAKE_INIT_TAG_CPP

typedef unsigned int size_t;
typedef unsigned long u_long;
typedef unsigned int u_int;
extern "C" void *memcpy(void *dst, const void *src, size_t n);

typedef struct {
    u_long EN1:1;
    u_long EN2:1;
    u_long CRTMD:3;
    u_long MMOD:1;
    u_long AMOD:1;
    u_long SLBG:1;
    u_long ALP:8;
    u_long p0:16;
    u_long p1:32;
} sceGsPmode;

typedef struct {
    sceGsPmode pmode;
    u_long smode2;
    u_long dispfb;
    u_long display;
    u_long bgcolor;
} sceGsDispEnv;

typedef struct {
    sceGsDispEnv disp[2];
    char pad[816 - 80];
} sceGsDBuffDc;

extern "C" void sceGsSetDefDBuffDc(sceGsDBuffDc *db, short psm, short w, short h, short ztest, short zpsm, short clear);

struct WBUF_DISP {
    sceGsDispEnv disp;
    u_long pad[2];
};

struct WBUF_DRAW_PKT {
    u_long dmatag;
    u_int vif0;
    u_int vif1;
    u_long giftag[2];
    u_long ad[13][2];
    u_long endtag;
    u_int end0;
    u_int end1;
};

struct WBUF_CLEAR_PKT {
    u_long dmatag;
    u_int vif0;
    u_int vif1;
    u_long giftag[2];
    u_long ad[8][2];
    u_long endtag;
    u_int end0;
    u_int end1;
};

class classSYSTEM {
public:
    char pad0[10];
    unsigned char m0a;
    char pad1[0x213c - 0xb];
    WBUF_CLEAR_PKT *mpClear;
    WBUF_DISP *mpDisp;
    char pad2[0x26b0 - 0x2144];
    WBUF_DISP mDisp[2];
    WBUF_DRAW_PKT mDraw[2];
    WBUF_CLEAR_PKT mClear[2];
    void wbuf_make_init_tag(short psm, short w, short h, short ztest, short zpsm, short clear);
};

void classSYSTEM::wbuf_make_init_tag(short psm, short w, short h, short ztest, short zpsm, short clear)
{
    sceGsDBuffDc db;
    int i;

    sceGsSetDefDBuffDc(&db, psm, w, h, ztest, zpsm, clear);
    memcpy(&mDisp[0].disp, &db.disp[0], sizeof(sceGsDispEnv));
    memcpy(&mDisp[1].disp, &db.disp[1], sizeof(sceGsDispEnv));
    mDisp[0].disp.pmode.EN1 = mDisp[1].disp.pmode.EN1 = 1;
    mDisp[0].disp.pmode.EN2 = mDisp[1].disp.pmode.EN2 = 0;
    mDisp[0].disp.pmode.ALP = mDisp[1].disp.pmode.ALP = 255;

    for (i = 0; i < 2; i++) {
        mDraw[i].dmatag = 0x1000000e;
        mDraw[i].vif0 = 0;
        mDraw[i].vif1 = 0x5000000e;
        mDraw[i].endtag = 0x70000000;
        mDraw[i].end0 = 0;
        mDraw[i].end1 = 0;
        mDraw[i].giftag[0] = 0x100000000000800dUL;
        mDraw[i].giftag[1] = 0xe;
        mDraw[i].ad[0][1] = 0x4c;
        mDraw[i].ad[1][1] = 0x4d;
        mDraw[i].ad[0][0] = 0x80000;
        mDraw[i].ad[1][0] = 0x80000;
        mDraw[i].ad[2][1] = 0x18;
        mDraw[i].ad[3][1] = 0x19;
        mDraw[i].ad[4][1] = 0x47;
        mDraw[i].ad[4][0] = 0x30000;
        mDraw[i].ad[5][1] = 0;
        mDraw[i].ad[5][0] = 6;
        mDraw[i].ad[6][1] = 1;
        mDraw[i].ad[6][0] = 0x100000000UL;
        mDraw[i].ad[7][1] = 0xd;
        mDraw[i].ad[7][0] = 0x79007000;
        mDraw[i].ad[8][1] = 5;
        mDraw[i].ad[8][0] = 0x87009000UL;
        mDraw[i].ad[9][1] = 0x47;
        mDraw[i].ad[9][0] = 0x517fd;
        mDraw[i].ad[10][1] = 8;
        mDraw[i].ad[10][0] = 0;
        mDraw[i].ad[11][1] = 9;
        mDraw[i].ad[11][0] = 0;
        mDraw[i].ad[12][1] = 0x3f;
    }
    for (i = 0; i < 2; i++) {
        mClear[i].dmatag = 0x10000009;
        mClear[i].vif0 = 0;
        mClear[i].vif1 = 0x50000009;
        mClear[i].endtag = 0x70000000;
        mClear[i].end0 = 0;
        mClear[i].end1 = 0;
        mClear[i].giftag[0] = 0x1000000000008008UL;
        mClear[i].giftag[1] = 0xe;
        mClear[i].ad[0][1] = 0x4c;
        mClear[i].ad[1][1] = 0x4d;
        mClear[i].ad[0][0] = 0x80000;
        mClear[i].ad[1][0] = 0x80000;
        mClear[i].ad[2][1] = 0x18;
        mClear[i].ad[3][1] = 0x19;
        mClear[i].ad[4][1] = 0x47;
        mClear[i].ad[4][0] = 0x517fd;
        mClear[i].ad[5][1] = 8;
        mClear[i].ad[5][0] = 0;
        mClear[i].ad[6][1] = 9;
        mClear[i].ad[6][0] = 0;
        mClear[i].ad[7][1] = 0x3f;
    }
    mpDisp = &mDisp[m0a];
    mpClear = &mClear[m0a];
}

#endif
