// Same-file build with a never-called double-maths stand-in function
// (zz_unit_double_state / *_unit_double_state, passed as --callee) that
// recreates the unit state where an earlier function of the original
// file did double maths (TOOLS.md section 6, a0/a1 rule). Approved by
// saeid on 2026-12-07.

double zz_unit_double_state(double a, double b)
{
    return a * b;
}

// classGAUGE::entry00_life_gauge at 0x20f400 (c_cockpit.cpp)

#ifndef RECOVERED_ENTRY00_LIFE_GAUGE_CPP
#define RECOVERED_ENTRY00_LIFE_GAUGE_CPP

class classANM_SPR;
class classPRIM_OT;
class classTEX_HANDLE;
class classWORK_MAN;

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

struct GAUGE_PARAM {
    int mType;
    union {
        unsigned char mAbe;
        unsigned int mAttr;
    };
};

struct WEAPON_ATTR {
    unsigned long long attr;
};

class classEMNPC_CORE;

class classWEAPON {
public:
    unsigned char _pad_0[0x380];
    short mLife;                    // +0x380
    short mLife_max;                // +0x382
};

class classCTRL;

struct CTRL01_FREE {
    classCTRL * mpPl;               // +0x00
    classEMNPC_CORE * mpNpc;        // +0x04
    unsigned char _pad_8[0x2d - 0x8];
    unsigned char mIcon;            // +0x2d
    unsigned char _pad_2e[0x34 - 0x2e];
    int mNum0;                      // +0x34
    int mNum1;                      // +0x38
    int mMax;                       // +0x3c
    int mCnt;                       // +0x40
    unsigned char _pad_44[2];
    short mLap;                     // +0x46
    unsigned char _pad_48[0x39 - 0x48 + 0x10];
};

class classCTRL {
public:
    unsigned char _pad_0[2];
    unsigned char mId;              // +0x02
    unsigned char _pad_3[0x18 - 3];
    unsigned char mStat;            // +0x18
    unsigned char _pad_19[0x90 - 0x19];
    float mPos_x;                   // +0x90
    float _pos_y;                   // +0x94
    float mPos_z;                   // +0x98
    unsigned char _pad_9c[0x3a4 - 0x9c];
    CTRL01_FREE * mpCf;             // +0x3a4
};

struct CTRL_FREE_LAP {
    unsigned char _pad_0[0x39];
    signed char mLap_max;           // +0x39
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[2];
    unsigned char mId;              // +0x02
    unsigned char _pad_3[0x380 - 3];
    short mHp;                      // +0x380
    short mHp_max;                  // +0x382
    unsigned char _pad_384[0x534 - 0x384];
    classWEAPON * mpArmor1;         // +0x534
    classWEAPON * mpArmor2;         // +0x538
    unsigned char _pad_53c[0x544 - 0x53c];
    classWEAPON * mpArmor0;         // +0x544
};
typedef classEMNPC_CORE classPLAYER;

struct WORK_MAN_LIST {
    WORK_MAN_LIST * next;
    classCTRL * pWork;
};

struct WORK_MAN {
    unsigned char _pad_0[0x30];
    WORK_MAN_LIST * mpCtrl_list;    // +0x30
};

struct CKP_WORK {
    unsigned char mHand_item[4][4]; // +0x00
    unsigned char _pad_10[8];
    int mKey[4];                    // +0x18
    unsigned char _pad_28[0x10];
    unsigned int mColor[16];        // +0x38
    unsigned char _pad_78[0x43a0 - 0x78];
    classANM_SPR * mpAnm;           // +0x43a0
    classANM_SPR * mpAnm2;          // +0x43a4
    unsigned char _pad_43a8[6];
    short mGet_x;                   // +0x43ae
    unsigned char _pad_43b0[0x43dd - 0x43b0];
    unsigned char mMap_off;         // +0x43dd
    signed char mKey_x;             // +0x43de
    unsigned char _pad_43df;
    short mGet_y;                   // +0x43e0
    unsigned char _pad_43e2;
    unsigned char mFlag[30];        // +0x43e3
};

struct GOLD_INFO {
    unsigned short mGold;
    unsigned short _pad;
};

class classGAUGE {
public:
    GAUGE_PARAM * mpParam;          // +0x00
    classTEX_HANDLE * mpTex;        // +0x04
    unsigned char _pad_8[8];
    int mOrg;                       // +0x10
    int mDisp;                      // +0x14
    int mMax;                       // +0x18
    unsigned char _pad_1c[0x78 - 0x1c];
    unsigned char mCol0;            // +0x78
    unsigned char mCol1;            // +0x79
    unsigned char mKind;            // +0x7a
    unsigned char _pad_7b[0x80 - 0x7b];
    unsigned int mRgba;             // +0x80
    void entry00_life_gauge(float, unsigned int);
};

extern WORK_MAN DAT_004e69e0;
extern int DAT_004f0800;
extern classANM_SPR DAT_004ffb00;
extern CKP_WORK DAT_004ff610;
extern SPRT_UV * DAT_004ecd3c;
extern WEAPON_ATTR DAT_00434570[];
extern unsigned char DAT_00436270[];
extern signed char DAT_004411c0[];
extern GAUGE_PARAM DAT_004411d0[];
extern GOLD_INFO DAT_00551c00[];
extern unsigned short DAT_004be2e8;
extern short DAT_004be2e0;
extern unsigned char DAT_004be318;
extern unsigned short DAT_004be338;
extern unsigned int DAT_00552230;
extern unsigned int DAT_00552240;
extern unsigned char DAT_0055140f;
extern unsigned char DAT_00551404;

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" void entry(classPRIM_OT *, void *, unsigned int);
extern "C" int spr_gp_disp(classANM_SPR *, unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);
extern "C" int ctrl02_get_kakashi_break_num(void);

#define SPRT_SET(p, tag1, rgba, uv1, z, xy1, uv0, xy0, f, pri) \
    (p)->mTag0 = 0x80000000; \
    (p)->mTag1 = (tag1); \
    (p)->mRgba = (rgba); \
    (p)->mUv1 = (uv1); \
    (p)->mZ = (z); \
    (p)->mXy1 = (xy1); \
    (p)->mUv0 = (uv0); \
    (p)->mXy0 = (xy0); \
    (p)->mpTex = mpTex; \
    (p)->mU = 0; \
    (p)->mV = 0; \
    (p)->mTag1 |= 0x32000; \
    (p)->mF = (f); \
    entry((classPRIM_OT *)&DAT_004f0800, (p), (pri))

#define SPRT_SET_P(p, tag1, rgba, uv1, z, xy1, uv0, xy0, pri) \
    (p)->mTag0 = 0x80000000; \
    (p)->mTag1 = (tag1); \
    (p)->mRgba = (rgba); \
    (p)->mUv1 = (uv1); \
    (p)->mZ = (z); \
    (p)->mXy1 = (xy1); \
    (p)->mUv0 = (uv0); \
    (p)->mXy0 = (xy0); \
    (p)->mpTex = mpTex; \
    (p)->mU = 0; \
    (p)->mV = 0; \
    (p)->mTag1 |= DAT_004411d0[4].mAbe << 11; \
    (p)->mF = DAT_004411d0[4].mAttr >> 8; \
    entry((classPRIM_OT *)&DAT_004f0800, (p), (pri))

#define WEP_ATTR(no) (DAT_00434570[DAT_00436270[no]].attr & 3)

static inline unsigned int clamp2(unsigned int x)
{
    unsigned int r = x;
    if (x < 2) {
        r = 2;
    }
    return r;
}
static inline unsigned int clamp2b(unsigned int x)
{
    if (x < 2) {
        return 2;
    }
    return x;
}
static inline unsigned int get_base_life(void)
{
    classPLAYER * p = get_pl_work_adr((classWORK_MAN *)&DAT_004e69e0, 0, 0);
    if (!p) {
        return 16;
    }
    switch (p->mId & 0xf0) {
    case 0:
        return 11;
    case 16:
        return 3;
    default:
        return 10;
    }
}

static inline int imin(int a, int b) { return a < b ? a : b; }
static inline unsigned short num_spr(unsigned char degit)
{
    return degit == 0 ? 45 : degit + 35;
}

void classGAUGE::entry00_life_gauge(float, unsigned int)
{
    unsigned int alpha;
    int org;
    int cur;
    int max;
    unsigned short vital;
    SPRT_UV * pSprt;
    classPLAYER * pPl = get_pl_work_adr((classWORK_MAN *)&DAT_004e69e0, 0, 0);
    WORK_MAN_LIST * pList;
    classCTRL * pCtr;
    classCTRL * pCtr_pl;
    CTRL01_FREE * pCf;
    unsigned int life_tmp;
    unsigned int base_life;
    float map_pos_x;
    float map_pos_y;
    unsigned char map_x;
    unsigned char map_y;
    unsigned char now_lap;
    unsigned char lap_max;
    int scarecrow_num;
    unsigned int armor_life_max;
    unsigned int armor_life = 0;
    classWEAPON * pWeapon;
    unsigned char armor_flag;
    int x_hosei;
    unsigned short gold;
    unsigned char degit;
    unsigned char i;
    unsigned char cnt;

    pCf = 0;
    signed char lap_add_x[10] = {0, 0, -1, -1, -1, -1, 1, 0, 0, 0};
    signed char lap_add_y[10] = {0, 0, 0, -1, -1, 0, -1, 0, -1, 0};
    if (!pPl) {
        return;
    }
    base_life = get_base_life();
    org = mOrg / base_life;
    cur = mDisp / base_life;
    max = mMax / base_life;
    alpha = 0x7f000000;
    switch (pPl->mId) {
    case 0:
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
        life_tmp = mOrg <= mDisp ? org : cur;
        if (life_tmp) {
            pSprt = *(SPRT_UV * volatile *)&DAT_004ecd3c;
            SPRT_SET(pSprt, 0x20280356, 0x7f007f7f, 0x79d073b0, 0xfffff9, (life_tmp << 4) | 0x500000, 0x2e00030, 0x3300050, 127, 3);
            DAT_004ecd3c = pSprt + 1;
        }
        if (mOrg < mDisp) {
            pSprt = DAT_004ecd3c;
            SPRT_SET(pSprt, 0x20280356, 0x8010105f, (((life_tmp + 1851) << 4) & 0xffff) | 0x79d00000, 0xfffff9, ((cur - org) << 4) | 0x500000, 0x2e00030, 0x3300050, 128, 3);
            DAT_004ecd3c = pSprt + 1;
        }
        if (mOrg < mMax / 6 && mOrg >= 0) {
            pSprt = DAT_004ecd3c;
            SPRT_SET(pSprt, 0x20280356, mRgba, (((cur + 1851) << 4) & 0xffff) | 0x79d00000, 0xfffff9, ((max - cur) << 4) | 0x500000, 0x2e00030, 0x3300050, 128, 3);
            DAT_004ecd3c = pSprt + 1;
        }
        spr_gp_disp(&DAT_004ffb00, 0, 20, 1920, 896, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
        life_tmp = pPl->mHp / base_life;
        spr_gp_disp(&DAT_004ffb00, 1, 20, 2816, 448, 0xfffff9, 2, 0x7f7f7f7f, (life_tmp - 117) * 256 / 8, 256, 0);
        spr_gp_disp(&DAT_004ffb00, 2, 20, (life_tmp - 5) << 4, 896, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
        if (pPl->mHp_max >= 0 && (pPl->mpArmor0 || pPl->mpArmor1 || pPl->mpArmor2)) {
            armor_life_max = 0;
            armor_life = 0;
            if (pPl->mpArmor0) {
                armor_life_max += pPl->mpArmor0->mLife_max;
                armor_life += pPl->mpArmor0->mLife;
            }
            if (pPl->mpArmor1) {
                armor_life_max += pPl->mpArmor1->mLife_max;
                armor_life += pPl->mpArmor1->mLife;
            }
            if (pPl->mpArmor2) {
                armor_life_max += pPl->mpArmor2->mLife_max;
                armor_life += pPl->mpArmor2->mLife;
            }
            if (armor_life > 800) {
                armor_life = 800;
            } else if (armor_life < 2) {
                armor_life = 2;
            }
            if (armor_life_max > 800) {
                armor_life_max -= 800;
                armor_flag = 1;
            } else {
                armor_flag = 0;
            }
            spr_gp_disp(&DAT_004ffb00, 86, 20, 1920, 896, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
            spr_gp_disp(&DAT_004ffb00, 89, 20, 1920, 896, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
            pSprt = DAT_004ecd3c;
            SPRT_SET(pSprt, 0x20280356, 0x7f007f00, 0x7a687ac0, 0xfffff9, (((armor_life_max << 6) / 800) << 4) | 0x400000, 0x2e00030, 0x3300050, 127, 0);
            DAT_004ecd3c = pSprt + 1;
            pSprt = *(SPRT_UV * volatile *)&DAT_004ecd3c;
            SPRT_SET(pSprt, 0x20280356, 0x7f606060, 0x7a387af0, 0xfffff9, ((clamp2(armor_life = (armor_life << 6) / 800) - 2) << 4) | 0x1000000, 0x700d80, 0x1700e00, 127, 0);
            DAT_004ecd3c = pSprt + 1;
            spr_gp_disp(&DAT_004ffb00, 88, 20, (armor_life + 108) << 4, 896, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
            if (armor_flag) {
                spr_gp_disp(&DAT_004ffb00, 59, 20, 4128, 736, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
                spr_gp_disp(&DAT_004ffb00, 36, 20, 4192, 736, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
            }
        }
        i = DAT_004ff610.mHand_item[2][0] != 255 ? 2 : 0;
        if (WEP_ATTR(DAT_004ff610.mHand_item[i][0]) == 3) {
            spr_gp_disp(&DAT_004ffb00, 7, 20, 1920, 896, 0xfffff9, 2, DAT_004ff610.mColor[mCol1] | 0x7f000000, 256, 256, 0);
            spr_gp_disp(&DAT_004ffb00, 4, 20, 1920, 896, 0xfffff9, 4, 0x7f7f7f7f, 256, 256, 0);
        } else {
            spr_gp_disp(&DAT_004ffb00, 6, 20, 1920, 896, 0xfffff9, 2, DAT_004ff610.mColor[mCol0] | 0x7f000000, 256, 256, 0);
            spr_gp_disp(&DAT_004ffb00, 5, 20, 1920, 896, 0xfffff9, 2, DAT_004ff610.mColor[mCol1] | 0x7f000000, 256, 256, 0);
            spr_gp_disp(&DAT_004ffb00, 3, 20, 1920, 896, 0xfffff9, 4, 0x7f7f7f7f, 256, 256, 0);
        }
        if (DAT_004be318 == 4) {
            if (DAT_00552240 & 0x80000) {
                spr_gp_disp(&DAT_004ffb00, 121, 20, 592, 5728, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
            } else {
                spr_gp_disp(&DAT_004ffb00, 111, 20, 592, 5728, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
            }
            if (DAT_00552240 & 0x20000) {
                spr_gp_disp(&DAT_004ffb00, 110, 20, 1104, 5728, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
            } else {
                spr_gp_disp(&DAT_004ffb00, 100, 20, 1104, 5728, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
            }
            if (DAT_00552240 & 0x40000) {
                spr_gp_disp(&DAT_004ffb00, 143, 20, 592, 6432, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
            } else {
                spr_gp_disp(&DAT_004ffb00, 133, 20, 592, 6432, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
            }
            if (DAT_00552240 & 0x10000) {
                spr_gp_disp(&DAT_004ffb00, 132, 20, 1104, 6432, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
            } else {
                spr_gp_disp(&DAT_004ffb00, 122, 20, 1104, 6432, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
            }
        }
        break;
    case 3:
    case 10:
        if (DAT_004be2e8 != 55) {
            pCtr_pl = 0;
            for (pList = DAT_004e69e0.mpCtrl_list; pList; pList = pList->next) {
                pCtr = pList->pWork;
                if (pCtr->mId != 1) {
                    continue;
                }
                map_pos_x = pCtr->mPos_x - 72000.0f;
                map_pos_y = pCtr->mPos_z - 93300.0f;
                map_pos_x = 152.0 * map_pos_x / 54000.0;
                map_pos_y = 13.0 * map_pos_y / 9000.0;
                map_x = map_pos_x;
                map_y = map_pos_y;
                if ((pCtr->mStat >> 4) > 4) {
                    pCf = pCtr->mpCf;
                    {
                        pCtr_pl = pCtr;
                        spr_gp_disp(DAT_004ff610.mpAnm, 8, 20, (map_x + 334) << 4, (map_y + 14) << 5, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
                    }
                } else if ((pCtr->mpCf->mpNpc && pCtr->mpCf->mpNpc->mHp_max < 0) || pCtr->mpCf->mNum1 <= 0 || pCtr->mpCf->mNum0 <= 0) {
                    spr_gp_disp(DAT_004ff610.mpAnm, 15, 20, (map_x + 334) << 4, (map_y + 14) << 5, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
                } else {
                    spr_gp_disp(DAT_004ff610.mpAnm, 7, 20, (map_x + 334) << 4, (map_y + 14) << 5, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
                }
            }
            if (!DAT_004ff610.mMap_off) {
                spr_gp_disp(DAT_004ff610.mpAnm, 14, 20, 1920, 896, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
            }
            life_tmp = mOrg <= mDisp ? org : cur;
            if (life_tmp) {
                pSprt = DAT_004ecd3c;
                SPRT_SET(pSprt, 0x20280356, 0x7f007f7f, 0x79d073b0, 0xfffff9, (life_tmp << 4) | 0x500000, 0x2e00030, 0x3300050, 127, 3);
                DAT_004ecd3c = pSprt + 1;
            }
            if (mOrg < mDisp) {
                pSprt = DAT_004ecd3c;
                SPRT_SET(pSprt, 0x20280356, 0x8010105f, (((life_tmp + 1851) << 4) & 0xffff) | 0x79d00000, 0xfffff9, ((cur - org) << 4) | 0x500000, 0x2e00030, 0x3300050, 128, 3);
                DAT_004ecd3c = pSprt + 1;
            }
            if (mOrg < mMax / 6 && mOrg >= 0) {
                pSprt = DAT_004ecd3c;
                SPRT_SET(pSprt, 0x20280356, mRgba, (((cur + 1851) << 4) & 0xffff) | 0x79d00000, 0xfffff9, ((max - cur) << 4) | 0x500000, 0x2e00030, 0x3300050, 128, 3);
                DAT_004ecd3c = pSprt + 1;
            }
            life_tmp = pPl->mHp / base_life;
            spr_gp_disp(DAT_004ff610.mpAnm, 12, 20, 1920, 896, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
            spr_gp_disp(&DAT_004ffb00, 1, 20, 2304, 448, 0xfffff9, 2, 0x7f7f7f7f, (life_tmp - 85) * 256 / 8, 256, 0);
            spr_gp_disp(&DAT_004ffb00, 2, 20, (life_tmp - 6) << 4, 896, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
            if (!pCf || !pCf->mMax) {
                vital = 62;
            } else {
                vital = pCf->mCnt * 62 / pCf->mMax;
            }
            pSprt = DAT_004ecd3c;
            SPRT_SET_P(pSprt, 0x202801d6, 0x7f0000ff, 0x7a587850, 0xfffff9, (vital << 4) | 0x700000, 0x2000030, 0x2100040, 3);
            DAT_004ecd3c = pSprt + 1;
            spr_gp_disp(DAT_004ff610.mpAnm, (unsigned char)(pCf == 0 ? 0 : pCf->mIcon), 20, 7424, 5856, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
            spr_gp_disp(DAT_004ff610.mpAnm, 13, 20, 7408, 5888, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
            spr_gp_disp(DAT_004ff610.mpAnm, 6, 20, 6640, 640, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
            switch ((unsigned char)(DAT_0055140f == 0 ? (DAT_00551404 == 2 ? 1 : DAT_00551404) : 2)) {
            case 1:
            case 2:
                x_hosei = 0;
                break;
            case 4:
                x_hosei = -10;
                break;
            case 5:
                x_hosei = -5;
                break;
            case 6:
                x_hosei = -11;
                break;
            case 7:
                x_hosei = -4;
                break;
            case 8:
                x_hosei = 0;
                break;
            }
            spr_gp_disp(DAT_004ff610.mpAnm, 9, 20, (x_hosei + 434) << 4, 5088, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
            if (pCtr_pl) {
#define LAP_MAX (((CTRL_FREE_LAP *)pCtr_pl->mpCf->mpPl->mpCf)->mLap_max)
                now_lap = pCtr_pl->mpCf->mLap + 1 > LAP_MAX ? LAP_MAX : pCtr_pl->mpCf->mLap + 1;
                lap_max = LAP_MAX;
                spr_gp_disp(&DAT_004ffb00, now_lap + 35, 20, (lap_add_x[now_lap] + 452) << 4, (lap_add_y[now_lap] + 159) << 5, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
                spr_gp_disp(&DAT_004ffb00, 56, 20, 7568, 5056, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
                spr_gp_disp(&DAT_004ffb00, lap_max + 35, 20, (lap_add_x[lap_max] + 481) << 4, (lap_add_y[lap_max] + 159) << 5, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
            }
        } else {
            spr_gp_disp(DAT_004ff610.mpAnm, 16, 20, 784, 960, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
            spr_gp_disp(DAT_004ff610.mpAnm, 17, 20, 7040, 800, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
            spr_gp_disp(&DAT_004ffb00, 59, 20, 7168, 800, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
            scarecrow_num = ctrl02_get_kakashi_break_num();
            if (scarecrow_num > 99) {
                scarecrow_num = 99;
            }
            spr_gp_disp(&DAT_004ffb00, scarecrow_num / 10 ? scarecrow_num / 10 + 25 : 35, 20, 7552, 800, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
            spr_gp_disp(&DAT_004ffb00, scarecrow_num % 10 ? scarecrow_num % 10 + 25 : 35, 20, 7808, (DAT_004411c0[scarecrow_num % 10] + 25) << 5, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
            for (pList = DAT_004e69e0.mpCtrl_list; pList; pList = pList->next) {
                pCtr = pList->pWork;
                if (pCtr->mId == 1 && (pCtr->mStat >> 4) > 4) {
                    pCf = pCtr->mpCf;
                }
            }
            if (!pCf || !pCf->mMax) {
                vital = 62;
            } else {
                vital = pCf->mCnt * 62 / pCf->mMax;
            }
            pSprt = DAT_004ecd3c;
            SPRT_SET_P(pSprt, 0x202801d6, 0x7f0000ff, 0x7a7073e0, 0xfffff9, (vital << 4) | 0x800000, 0x2000030, 0x2100040, 3);
            DAT_004ecd3c = pSprt + 1;
        }
        break;
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
        if (!DAT_004ff610.mKey[0] && !DAT_004ff610.mKey[1] && !DAT_004ff610.mKey[2] && !DAT_004ff610.mKey[3]) {
            DAT_004ff610.mKey_x = 127;
        } else {
            spr_gp_disp(&DAT_004ffb00, 79, 20, (69 - DAT_004ff610.mKey_x) << 4, 672, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
            spr_gp_disp(&DAT_004ffb00, 144, 20, (69 - DAT_004ff610.mKey_x) << 4, 672, 0xfffff9, 3, 0x7f7f7f7f, 256, 256, 0);
            spr_gp_disp(&DAT_004ffb00, 81, 20, (69 - DAT_004ff610.mKey_x) << 4, 672, 0xfffff9, 2, DAT_004ff610.mColor[mCol0] | 0x7f000000, 256, 256, 0);
            spr_gp_disp(&DAT_004ffb00, 80, 20, (69 - DAT_004ff610.mKey_x) << 4, 672, 0xfffff9, 2, DAT_004ff610.mColor[mCol1] | 0x7f000000, 256, 256, 0);
            DAT_004ff610.mKey_x -= 12;
            if (DAT_004ff610.mKey_x < 0) {
                DAT_004ff610.mKey_x = 0;
            }
        }
        spr_gp_disp(&DAT_004ffb00, 58, 20, 672, 6688, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
        {
            unsigned char f;
            unsigned char no;
            int type;
            type = (DAT_004be338 >> 4) & 0xf;
            f = 1;
            if (type != 0 && type != 3) {
                f = 0;
            }
            no = f ? 0 : (type == 1 ? 1 : 2);
            gold = DAT_00551c00[no].mGold;
        }
        cnt = 0;
        if (gold > 999) {
            gold = 999;
        }
        degit = gold / 100;
        if (degit != 0) {
            spr_gp_disp(&DAT_004ffb00, (unsigned short)(degit == 0 ? 45 : degit + 35), 20, (cnt * 12 + 62) << 4, 6688, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
            cnt++;
        }
        degit = gold / 10 % 10;
        if (degit != 0 || (cnt = cnt) != 0) {
            spr_gp_disp(&DAT_004ffb00, (unsigned short)(degit == 0 ? 45 : degit + 35), 20, (cnt * 12 + 62) << 4, 6688, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
            cnt++;
        }
        degit = gold % 10;
        spr_gp_disp(&DAT_004ffb00, (unsigned short)(degit == 0 ? 45 : degit + 35), 20, (cnt * 12 + 62) << 4, 6688, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
        if (DAT_00552230 & 0x1000000) {
            if (DAT_004ff610.mGet_x != 128) {
                life_tmp = (((116 - DAT_004ff610.mGet_x) * 63 / 116) << 8) + (DAT_004ff610.mGet_x * 64 / 116 + 63);
                pSprt = DAT_004ecd3c;
                SPRT_SET(pSprt, 0x20280356, life_tmp | 0x7f000000,
                         ((4262 - DAT_004ff610.mGet_x) << 19) | 0x8e80, 0xfffffa, (DAT_004ff610.mGet_x << 20) | 0x80, 0x2e00040, 0x3000060, 127, 3);
                DAT_004ecd3c = pSprt + 1;
                alpha = 0x7f000000;
                spr_gp_disp(&DAT_004ffb00, 82, 20, 7872, 4576, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
                spr_gp_disp(&DAT_004ffb00, 83, 20, 7872, 6176, 0xfffff9, 2, 0x7f7f7f7f, 256, 4096, 0);
                spr_gp_disp(&DAT_004ffb00, 84, 20, 7872, 6176, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
            }
            DAT_004ff610.mGet_x = 128;
            if (DAT_004be2e8 == 181 && DAT_004be2e0 >= 4 && DAT_004be2e0 < 11) {
                unsigned char n = 0;
                for (i = 0; i < 30; i++) {
                    if (DAT_004ff610.mFlag[i] == 1) {
                        n++;
                    }
                }
                if (n == 30) {
                    pSprt = DAT_004ecd3c;
                    SPRT_SET(pSprt, 0x20280356, alpha | 0x7f1f1f, ((4059 - DAT_004ff610.mGet_y * 116 / 1800) << 19) | 0x8e80, 0xfffff8,
                             ((DAT_004ff610.mGet_y * 116 / 1800) << 20) | 0x80, 0x2e00040, 0x3000060, alpha >> 24, 2);
                    DAT_004ecd3c = pSprt + 1;
                    spr_gp_disp(&DAT_004ffb00, 82, 20, 7872, 1312, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
                    spr_gp_disp(&DAT_004ffb00, 83, 20, 7872, 2912, 0xfffff9, 2, 0x7f7f7f7f, 256, 4096, 0);
                    spr_gp_disp(&DAT_004ffb00, 84, 20, 7872, 2912, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
                }
            }
        }
        break;
    }
}

#endif
