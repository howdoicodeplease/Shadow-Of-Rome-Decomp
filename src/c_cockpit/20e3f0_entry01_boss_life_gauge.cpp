// Recovered from c_cockpit.cpp: entry01_boss_life_gauge at 0x20e3f0, 2776 bytes.
// entry01_boss_life_gauge__10classGAUGEFfUi

// classGAUGE::entry01_boss_life_gauge at 0x20e3f0 (c_cockpit.cpp)

#ifndef RECOVERED_ENTRY01_BOSS_LIFE_GAUGE_CPP
#define RECOVERED_ENTRY01_BOSS_LIFE_GAUGE_CPP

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
    void entry01_boss_life_gauge(float alpha, unsigned int no);
};

extern int DAT_004f0800;
extern classANM_SPR DAT_004ffb00;
extern classANM_SPR * DAT_005039b4;
extern SPRT_UV * DAT_004ecd3c;
extern classTEX_HANDLE * DAT_00503a18;

extern "C" void entry(classPRIM_OT *, void *, unsigned int);
extern "C" int spr_gp_disp(classANM_SPR *, unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);


#define SPRT_SET(p, rgba, uv1, xy1) \
    (p)->mTag0 = 0x80000000; \
    (p)->mTag1 = 0x20280356; \
    (p)->mRgba = (rgba); \
    (p)->mUv1 = (uv1); \
    (p)->mZ = 0xfffff9; \
    (p)->mXy1 = (xy1); \
    (p)->mUv0 = 0x2e00030; \
    (p)->mXy0 = 0x3300050; \
    (p)->mpTex = DAT_00503a18; \
    (p)->mU = 0; \
    (p)->mV = 0; \
    (p)->mTag1 |= 0x32000; \
    (p)->mF = 128; \
    entry((classPRIM_OT *)&DAT_004f0800, (p), 3)

void classGAUGE::entry01_boss_life_gauge(float alpha, unsigned int no)
{
    unsigned int rgb;
    SPRT_UV * pPckt;
    SPRT_UV * pSprt;
    unsigned int number;
    unsigned int y_hosei;
    signed char life_count;
    unsigned int x_hosei;
    int len;
    int disp;
    int org;

    org = mOrg;
    disp = mDisp;
    if (mKind & 0x40) {
        return;
    }
    y_hosei = (mKind & 0x80) ? -48 : 0;
    len = org <= disp ? org : disp;
    if (len) {
        number = (len % 2560) * 200 / 2560;
        life_count = len / 2560;
        if (number == 0 && life_count != 0) {
            number = 200;
            life_count--;
        }
        switch (life_count) {
        case 0:
            rgb = 0x7f7f;
            break;
        case 1:
            rgb = 0x30b0;
            break;
        case 2:
            rgb = 0xc06060;
            break;
        case 3:
            rgb = 0xe02020;
            break;
        case 4:
            rgb = 0x5000;
            break;
        default:
            rgb = 0xffffff;
            break;
        }
    } else {
        number = 0;
        life_count = 0;
    }
    if (org < disp) {
        if (org / 2560 != disp / 2560) {
            if (disp - org >= 2560) {
                pSprt = DAT_004ecd3c;
                SPRT_SET(pSprt, 0x8010105f, ((y_hosei + 4293) << 19) | 0x7220, (200 << 4) | 0x400000);
                DAT_004ecd3c = pSprt + 1;
            } else {
                pSprt = DAT_004ecd3c;
                SPRT_SET(pSprt, 0x8010105f, ((y_hosei + 4293) << 19) | 0x7220, (((disp - disp / 2560 * 2560) * 200 / 2560) << 4) | 0x400000);
                pPckt = pSprt + 1;
                SPRT_SET(pPckt, 0x8010105f, (((number + 1826) << 4) & 0xffff) | ((y_hosei + 4293) << 19), ((200 - number) << 4) | 0x400000);
                DAT_004ecd3c = pPckt + 1;
            }
        } else {
            x_hosei = (disp - org) * 200 / 2560;
            if (number + x_hosei >= 200) {
                pSprt = DAT_004ecd3c;
                SPRT_SET(pSprt, 0x8010105f, (((number + 1826) << 4) & 0xffff) | ((y_hosei + 4293) << 19), ((200 - number) << 4) | 0x400000);
                pPckt = pSprt + 1;
                SPRT_SET(pPckt, 0x8010105f, ((y_hosei + 4293) << 19) | 0x7220, ((x_hosei - (200 - number)) << 4) | 0x400000);
                DAT_004ecd3c = pPckt + 1;
            } else {
                pSprt = DAT_004ecd3c;
                SPRT_SET(pSprt, 0x8010105f, (((number + 1826) << 4) & 0xffff) | ((y_hosei + 4293) << 19), (x_hosei << 4) | 0x400000);
                DAT_004ecd3c = pSprt + 1;
            }
        }
    }
    pSprt = DAT_004ecd3c;
    SPRT_SET(pSprt, rgb | 0x80000000, (x_hosei = (y_hosei + 4293) << 19) | 0x7220, (number << 4) | 0x400000);
    DAT_004ecd3c = pSprt + 1;
    switch (life_count) {
    case 0:
        if (mOrg < 426 && mOrg >= 0) {
            rgb = mRgba;
            break;
        }
        goto skip;
    case 1:
        rgb = 0x80007f7f;
        break;
    case 2:
        rgb = 0x800030b0;
        break;
    case 3:
        rgb = 0x80c06060;
        break;
    case 4:
        rgb = 0x80c04040;
        break;
    case 5:
        rgb = 0x80005000;
        break;
    default:
        rgb = 0x80ffffff;
        break;
    }
    pSprt = DAT_004ecd3c;
    SPRT_SET(pSprt, rgb, (((number + 1826) << 4) & 0xffff) | x_hosei, ((200 - number) << 4) | 0x400000);
    DAT_004ecd3c = pSprt + 1;
skip:
    y_hosei >>= 1;
    spr_gp_disp(DAT_005039b4, mKind == 18 ? 1 : (mKind & 0x1f) - 7, 20, 368, (y_hosei + 200) << 5, 0xfffff9, 2, 0x807f7f7f, 256, 256, 0);
    number = (y_hosei + 212) << 5;
    spr_gp_disp(&DAT_004ffb00, 94, 20, 512, number, 0xfffff9, 2, 0x807f7f7f, 256, 256, 0);
    spr_gp_disp(&DAT_004ffb00, 95, 20, 512, number, 0xfffff9, 2, 0x807f7f7f, 6400, 256, 0);
    spr_gp_disp(&DAT_004ffb00, 96, 20, 3584, number, 0xfffff9, 2, 0x807f7f7f, 256, 256, 0);
    if (life_count > 0) {
        number = (y_hosei + 211) << 5;
        spr_gp_disp(&DAT_004ffb00, 59, 20, 4128, number, 0xfffff9, 2, 0x807f7f7f, 256, 256, 0);
        spr_gp_disp(&DAT_004ffb00, life_count + 35, 20, 4240, number, 0xfffff9, 2, 0x807f7f7f, 256, 256, 0);
    }
}

#endif
