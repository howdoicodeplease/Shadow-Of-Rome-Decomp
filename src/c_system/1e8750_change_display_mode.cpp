// Recovered from c_system.cpp: change_display_mode at 0x1e8750, 1004 bytes.
// big10 clean C

#ifndef RECOVERED_CHANGE_DISPLAY_MODE_CPP
#define RECOVERED_CHANGE_DISPLAY_MODE_CPP

// classSYSTEM::change_display_mode at 0x1e8750: reset the GS for NTSC or PAL
// and rebuild both display environments.

typedef unsigned long u_long;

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

struct WBUF_DISP {
    sceGsDispEnv disp;
    u_long pad[2];
};

class classSYSTEM {
public:
    char pad0[0x26b0];
    WBUF_DISP mDisp[2];
    void change_display_mode(int mode);
    void init_gs_reg(void);
};

struct CONFIG_DISP {
    unsigned char _pad_0[2];
    unsigned char mTv;          // +0x2
    unsigned char _pad_3[2];
    signed char mOfs_x;         // +0x5
    signed char mOfs_y;         // +0x6
};

extern unsigned int DAT_004ea168;
extern unsigned char DAT_00551402;
extern signed char DAT_00551405;
extern signed char DAT_00551406;

extern "C" int FUN_00101848(void *);
extern "C" int FUN_0010f7c0(int);
extern "C" int FUN_00101130(int);
extern "C" int FUN_001003c8(short, short, short, short);
extern "C" void sceGsSetDefDBuffDc(sceGsDBuffDc *, short, short, short, short, short, short);
extern "C" void *memcpy(void *, const void *, unsigned int);
extern "C" void vsync_callback(void);

#define SET_DISPLAY(dx, dy, magh, magv, dw, dh) \
    ((u_long)(dx) | ((u_long)(dy) << 12) | ((u_long)(magh) << 23) | \
     ((u_long)(magv) << 27) | ((u_long)(dw) << 32) | ((u_long)(dh) << 44))

static inline void disp_set(classSYSTEM *pSys, short h)
{
    sceGsDBuffDc db;
    int dx;
    int dy;

    sceGsSetDefDBuffDc(&db, 0, 512, h, 2, 49, 1);
    memcpy(&pSys->mDisp[0], &db.disp[0], 40);
    memcpy(&pSys->mDisp[1], &db.disp[1], 40);
    pSys->mDisp[0].disp.pmode.EN1 = pSys->mDisp[1].disp.pmode.EN1 = 1;
    pSys->mDisp[0].disp.pmode.EN2 = pSys->mDisp[1].disp.pmode.EN2 = 0;
    pSys->mDisp[0].disp.pmode.ALP = pSys->mDisp[1].disp.pmode.ALP = 255;
    dy = DAT_00551406;
    dx = DAT_00551405;
    if (DAT_00551402 == 2) {
        pSys->mDisp[0].pad[1] = pSys->mDisp[1].pad[1] =
            SET_DISPLAY(dx * 5 + 636, dy + 72, 4, 0, 2559, 509);
    } else {
        pSys->mDisp[0].pad[1] = pSys->mDisp[1].pad[1] =
            SET_DISPLAY(dx * 5 + 636, dy + 50, 4, 0, 2559, 447);
    }
}

void classSYSTEM::change_display_mode(int mode)
{
    int i;

    DAT_004ea168 |= 0x08000000;
    FUN_00101848(0);
    FUN_0010f7c0(0);
    FUN_00101130(0);
    while (FUN_00101130(0) == 0) {
    }
    if (mode == 2) {
        FUN_001003c8(0, 1, 3, 1);
    } else {
        FUN_001003c8(0, 1, 2, 1);
    }
    for (i = 0; i < 20; i++) FUN_00101130(0);
    init_gs_reg();
    FUN_00101848((void *)vsync_callback);
    if (mode == 2) {
        disp_set(this, 256);
    } else {
        disp_set(this, 224);
    }
    DAT_004ea168 &= ~0x08000000;
}

#endif
