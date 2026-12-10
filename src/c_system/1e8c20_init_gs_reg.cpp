// Recovered from c_system.cpp: init_gs_reg at 0x1e8c20, 624 bytes.
// group3 clean C

#ifndef RECOVERED_INIT_GS_REG_CPP
#define RECOVERED_INIT_GS_REG_CPP

typedef unsigned long u_long;
typedef unsigned int u_int;

struct GS_INIT_PKT {
    u_long dmatag;
    u_int vif0;
    u_int vif1;
    union {
        u_long giftag[2];
        u_int giftag32[4];
    };
};

struct GS_INIT_PKT_A {
    GS_INIT_PKT h;
    u_long ad[15][2];
};

struct GS_INIT_PKT_B {
    GS_INIT_PKT h;
    u_long ad[14][2];
};

class classSYSTEM {
public:
    char pad0[0x2150];
    GS_INIT_PKT_A mGsInitA;     // +0x2150
    GS_INIT_PKT_B mGsInitB;     // +0x2260
    void init_gs_reg();
};

extern "C" void FlushCache(int);
extern "C" void FUN_001011c8(int, int);

#define D2_CHCR (*(volatile u_int *)0x1000a000)
#define D2_QWC  (*(volatile u_int *)0x1000a020)
#define D2_TADR (*(volatile u_int *)0x1000a030)
#define GS_SMODE2 (*(volatile u_long *)0x12000020)
#define GS_BGCOLOR (*(volatile u_long *)0x120000e0)

void classSYSTEM::init_gs_reg()
{
    GS_INIT_PKT_A *pA = &mGsInitA;

    pA->h.dmatag = 0x70000010;
    pA->h.vif0 = 0;
    pA->h.giftag32[1] = 0;
    pA->h.giftag[0] = 0x100000000000800fUL;
    pA->h.giftag[1] = 0xe;
    pA->ad[0][1] = 0x45;
    pA->ad[0][0] = 0;
    pA->ad[1][1] = 0x22;
    pA->ad[1][0] = 1;
    pA->ad[2][1] = 0x1a;
    pA->ad[2][0] = 1;
    pA->ad[3][1] = 0x46;
    pA->ad[3][0] = 1;
    pA->ad[4][1] = 0x49;
    pA->ad[4][0] = 0;
    pA->ad[5][1] = 0x40;
    pA->ad[5][0] = 0xdf000001ff0000UL;
    pA->ad[6][1] = 0x4a;
    pA->ad[6][0] = 0;
    pA->ad[7][1] = 0x47;
    pA->ad[7][0] = 0x517fd;
    pA->ad[8][1] = 0x14;
    pA->ad[8][0] = 0x61;
    pA->ad[9][1] = 0x4e;
    pA->ad[9][0] = 0x310000b0;
    pA->ad[10][1] = 0x41;
    pA->ad[10][0] = 0xdf000001ff0000UL;
    pA->ad[11][1] = 0x4b;
    pA->ad[11][0] = 0;
    pA->ad[12][1] = 0x48;
    pA->ad[12][0] = 0x5020b;
    pA->ad[13][1] = 0x15;
    pA->ad[13][0] = 0x61;
    pA->ad[14][1] = 0x4f;
    pA->ad[14][0] = 0x310000b0;
    FlushCache(0);
    FUN_001011c8(0, 0);
    D2_QWC = 0;
    D2_TADR = (u_int)pA;
    D2_CHCR = 0x105;
    mGsInitB.h.dmatag = 0x7000000f;
    mGsInitB.h.vif0 = 0;
    mGsInitB.h.giftag32[1] = 0;
    mGsInitB.h.giftag[0] = 0x100000000000800eUL;
    mGsInitB.h.giftag[1] = 0xe;
    mGsInitB.ad[0][1] = 0x4c;
    mGsInitB.ad[1][1] = 0x4d;
    mGsInitB.ad[2][1] = 0x18;
    mGsInitB.ad[3][1] = 0x19;
    mGsInitB.ad[4][1] = 0x47;
    mGsInitB.ad[4][0] = 0x517fd;
    mGsInitB.ad[5][1] = 0x48;
    mGsInitB.ad[5][0] = 0x5020b;
    mGsInitB.ad[6][1] = 0x14;
    mGsInitB.ad[6][0] = 0x61;
    mGsInitB.ad[7][1] = 0x15;
    mGsInitB.ad[7][0] = 0x61;
    mGsInitB.ad[8][1] = 0x4e;
    mGsInitB.ad[8][0] = 0x310000b0;
    mGsInitB.ad[9][1] = 0x4f;
    mGsInitB.ad[9][0] = 0x310000b0;
    mGsInitB.ad[10][1] = 0x40;
    mGsInitB.ad[10][0] = 0xdf000001ff0000UL;
    mGsInitB.ad[11][1] = 0x41;
    mGsInitB.ad[11][0] = 0xdf000001ff0000UL;
    mGsInitB.ad[12][1] = 8;
    mGsInitB.ad[12][0] = 0;
    mGsInitB.ad[13][1] = 9;
    mGsInitB.ad[13][0] = 0;
    GS_SMODE2 = 3;
    GS_BGCOLOR = 0;
}

#endif
