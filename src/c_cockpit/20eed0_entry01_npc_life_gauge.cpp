// Recovered from c_cockpit.cpp: entry01_npc_life_gauge at 0x20eed0, 1324 bytes.
// c_cockpit; redundant (SPRT_UV *) cast on the first DAT_004ecd3c load keeps pSprt a named vreg, fixing the len/pSprt s3/s4 swap; signature (float alpha, unsigned int Timer) per DWARF FfUi

// classGAUGE::entry01_npc_life_gauge at 0x20eed0 (c_cockpit.cpp)

#ifndef RECOVERED_ENTRY01_NPC_LIFE_GAUGE_CPP
#define RECOVERED_ENTRY01_NPC_LIFE_GAUGE_CPP

class classANM_SPR;
class classPRIM_OT;
class classTEX_HANDLE;

struct SPRT_UV {
    unsigned int mTag0;             // +0x00
    unsigned int mTag1;             // +0x04
    unsigned int mRgba;             // +0x08
    unsigned char _pad_c[3];
    unsigned char mF;               // +0x0f
    classTEX_HANDLE * mpTex;        // +0x10
    short mU;                       // +0x14
    short mV;                       // +0x16
    unsigned int mUv0;              // +0x18
    unsigned int mXy0;              // +0x1c
    unsigned int mUv1;              // +0x20
    unsigned int mZ;                // +0x24
    unsigned int mXy1;              // +0x28
    unsigned int _pad_2c;
};

class classGAUGE {
public:
    unsigned char _pad_0[0x10];
    int mOrg;                       // +0x10
    int mDisp;                      // +0x14
    int mMax;                       // +0x18
    unsigned char _pad_1c[0x7a - 0x1c];
    unsigned char mKind;            // +0x7a
    unsigned char _pad_7b[0x80 - 0x7b];
    unsigned int mRgba;             // +0x80
    void entry01_npc_life_gauge(float alpha, unsigned int Timer);
};

extern int DAT_004f0800;
extern classANM_SPR DAT_004ffb00;
extern classANM_SPR DAT_00500aac;
extern SPRT_UV * DAT_004ecd3c;
extern classTEX_HANDLE * DAT_00503a18;

extern "C" void entry(classPRIM_OT *, void *, unsigned int);
extern "C" int spr_gp_disp(classANM_SPR *, unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);

static inline void gauge_sprt(unsigned int rgba, unsigned int uv1, unsigned int xy1)
{
    SPRT_UV * pSprt = DAT_004ecd3c;
    pSprt->mTag0 = 0x80000000;
    pSprt->mTag1 = 0x20280356;
    pSprt->mRgba = rgba;
    pSprt->mUv1 = uv1;
    pSprt->mZ = 0xfffff9;
    pSprt->mXy1 = xy1;
    pSprt->mUv0 = 0x2e00030;
    pSprt->mXy0 = 0x3300050;
    pSprt->mpTex = DAT_00503a18;
    pSprt->mU = 0;
    pSprt->mV = 0;
    pSprt->mTag1 |= 0x32000;
    pSprt->mF = 128;
    entry((classPRIM_OT *)&DAT_004f0800, pSprt, 3);
    DAT_004ecd3c = pSprt + 1;
}

static inline unsigned int get_npc_no(unsigned char kind)
{
    switch ((kind & 0xc0) >> 6) {
    case 0:
        return 0;
    case 3:
        return 2;
    default:
        return 1;
    }
}

void classGAUGE::entry01_npc_life_gauge(float alpha, unsigned int Timer)
{
    unsigned int npc_no;
    int org;
    int cur;
    SPRT_UV * pSprt;
    int len;
    unsigned int no;

    org = mOrg * 80 / mMax;
    cur = mDisp * 80 / mMax;
    switch ((mKind & 0xc0) >> 6) {
    case 0:
        npc_no = 0;
        break;
    case 3:
        npc_no = 2;
        break;
    default:
        npc_no = 1;
        break;
    }
    len = mOrg <= mDisp ? org : cur;
    if (len) {
        pSprt = (SPRT_UV *)DAT_004ecd3c;
        pSprt->mTag0 = 0x80000000;
        pSprt->mTag1 = 0x20280356;
        pSprt->mRgba = 0x80007f7f;
        pSprt->mUv1 = ((4293 - npc_no * 36) << 19) | 0x7260;
        pSprt->mZ = 0xfffff9;
        pSprt->mXy1 = ((len + 1) << 4) | 0x400000;
        pSprt->mUv0 = 0x2e00030;
        pSprt->mXy0 = 0x3300050;
        pSprt->mpTex = DAT_00503a18;
        pSprt->mU = 0;
        pSprt->mV = 0;
        pSprt->mTag1 |= 0x32000;
        pSprt->mF = 128;
        entry((classPRIM_OT *)&DAT_004f0800, pSprt, 3);
        DAT_004ecd3c = pSprt + 1;
    }
    if (mOrg < mDisp) {
        pSprt = DAT_004ecd3c;
        pSprt->mTag0 = 0x80000000;
        pSprt->mTag1 = 0x20280356;
        pSprt->mRgba = 0x8010105f;
        pSprt->mUv1 = (((len + 1830) << 4) & 0xffff) | ((4293 - npc_no * 36) << 19);
        pSprt->mZ = 0xfffff9;
        pSprt->mXy1 = ((cur - org) << 4) | 0x400000;
        pSprt->mUv0 = 0x2e00030;
        pSprt->mXy0 = 0x3300050;
        pSprt->mpTex = DAT_00503a18;
        pSprt->mU = 0;
        pSprt->mV = 0;
        pSprt->mTag1 |= 0x32000;
        pSprt->mF = 128;
        entry((classPRIM_OT *)&DAT_004f0800, pSprt, 3);
        DAT_004ecd3c = pSprt + 1;
    }
    if (mOrg < mMax / 6 && mOrg >= 0) {
        pSprt = DAT_004ecd3c;
        pSprt->mTag0 = 0x80000000;
        pSprt->mTag1 = 0x20280356;
        pSprt->mRgba = mRgba;
        pSprt->mUv1 = (((cur + 1830) << 4) & 0xffff) | ((4293 - npc_no * 36) << 19);
        pSprt->mZ = 0xfffff9;
        pSprt->mXy1 = ((80 - cur) << 4) | 0x400000;
        pSprt->mUv0 = 0x2e00030;
        pSprt->mXy0 = 0x3300050;
        pSprt->mpTex = DAT_00503a18;
        pSprt->mU = 0;
        pSprt->mV = 0;
        pSprt->mTag1 |= 0x32000;
        pSprt->mF = 128;
        entry((classPRIM_OT *)&DAT_004f0800, pSprt, 3);
        DAT_004ecd3c = pSprt + 1;
    }
    switch (mKind & 0x1f) {
    case 1:
        no = 270;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        no = 271;
        break;
    default:
        no = 0;
        break;
    }
    spr_gp_disp(&DAT_00500aac, no, 20, 448, (203 - npc_no * 18) << 5, 0xfffff9, 2, 0x807f7f7f, 256, 256, 0);
    cur = (212 - npc_no * 18) << 5;
    spr_gp_disp(&DAT_004ffb00, 94, 20, 624, cur, 0xfffff9, 2, 0x807f7f7f, 256, 256, 0);
    spr_gp_disp(&DAT_004ffb00, 95, 20, 624, cur, 0xfffff9, 2, 0x807f7f7f, 2560, 256, 0);
    spr_gp_disp(&DAT_004ffb00, 96, 20, 1776, cur, 0xfffff9, 2, 0x807f7f7f, 256, 256, 0);
}

#endif
