// Recovered from c_cockpit.cpp: entry_number at 0x209880, 932 bytes.
// locals in DWARF order

#ifndef RECOVERED_ENTRY_NUMBER_CPP
#define RECOVERED_ENTRY_NUMBER_CPP

// classCOCKPIT::entry_number at 0x209880 (c_cockpit.cpp).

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

class classWEAPON {
public:
    unsigned char _pad_0[0x380];
    short mLife_max;               // +0x380
    short mLife;                   // +0x382
};

class classPLAYER {
public:
    unsigned char _pad_0[0x51c];
    classWEAPON * mpWeapon[2];     // +0x51c
};

class classCOCKPIT {
public:
    unsigned char _pad_0[0x334];
    unsigned char mWeapon_set_pos[2]; // +0x334
    void entry_number(unsigned int number, unsigned int pos_x, unsigned int pos_y, unsigned char wep_type);
};

extern classWORK_MAN DAT_004e69e0;
extern int DAT_004f0800;
extern SPRT_UV * DAT_004ecd3c;
extern classTEX_HANDLE * DAT_00503a18;
extern unsigned int DAT_004ff648[];

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" void entry(classPRIM_OT *, void *, unsigned int);

#define LIFE_RATE(w) (((w)->mLife * 100) / (w)->mLife_max)

void classCOCKPIT::entry_number(unsigned int number, unsigned int pos_x, unsigned int pos_y, unsigned char wep_type)
{
    unsigned int alpha;
    void * pPckt;
    SPRT_UV * pSprt;
    unsigned int wep_life_max;
    classPLAYER * pPl;

    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    if (!number) {
        number = 1;
    }
    alpha = 0x7f000000;
    pPckt = DAT_004ecd3c;
    pSprt = (SPRT_UV *)pPckt;
    pSprt->mTag0 = 0x80000000;
    pSprt->mTag1 = 0x20280356;
    pSprt->mRgba = alpha | 0x7f7f;
    pSprt->mUv1 = (((pos_x + 1792) << 4) & 0xffff) | ((pos_y + 3872) << 19);
    pSprt->mZ = 0xfffff9;
    pSprt->mXy1 = (number << 4) | 0x400000;
    pSprt->mUv0 = 0x2e00030;
    pSprt->mXy0 = 0x3300050;
    pSprt->mpTex = DAT_00503a18;
    pSprt->mU = 0;
    pSprt->mV = 0;
    pSprt->mTag1 |= 0x32000;
    pSprt->mF = 127;
    entry((classPRIM_OT *)&DAT_004f0800, pSprt, 3);
    pSprt++;
    pPckt = pSprt;
    switch (wep_type) {
    case 0:
        wep_life_max = 26;
        if (pPl->mpWeapon[mWeapon_set_pos[0]]) {
            if (LIFE_RATE(pPl->mpWeapon[mWeapon_set_pos[0]]) < 20) {
                alpha = DAT_004ff648[mWeapon_set_pos[0]] & 0xff000000;
            } else {
                alpha = 0x20000000;
            }
        } else {
            alpha = 0x20000000;
        }
        break;
    case 1:
        wep_life_max = 26;
        if (pPl->mpWeapon[mWeapon_set_pos[1]]) {
            if (LIFE_RATE(pPl->mpWeapon[mWeapon_set_pos[1]]) < 20) {
                alpha = DAT_004ff648[mWeapon_set_pos[1]] & 0xff000000;
            } else {
                alpha = 0x20000000;
            }
        } else {
            alpha = 0x20000000;
        }
        break;
    case 2:
        wep_life_max = 56;
        if (pPl->mpWeapon[mWeapon_set_pos[0]]) {
            if (LIFE_RATE(pPl->mpWeapon[mWeapon_set_pos[0]]) < 20) {
                alpha = DAT_004ff648[mWeapon_set_pos[0]] & 0xff000000;
            } else {
                alpha = 0x20000000;
            }
        } else {
            alpha = 0x20000000;
        }
        break;
    }
    ((SPRT_UV *)pPckt)->mTag0 = 0x80000000;
    ((SPRT_UV *)pPckt)->mTag1 = 0x20280356;
    ((SPRT_UV *)pPckt)->mRgba = alpha | 0x10102f;
    ((SPRT_UV *)pPckt)->mUv1 = (((pos_x + number + 1792) << 4) & 0xffff) | ((pos_y + 3872) << 19);
    ((SPRT_UV *)pPckt)->mZ = 0xfffff9;
    ((SPRT_UV *)pPckt)->mXy1 = ((wep_life_max - number) << 4) | 0x400000;
    ((SPRT_UV *)pPckt)->mUv0 = 0x2e00030;
    ((SPRT_UV *)pPckt)->mXy0 = 0x3300050;
    ((SPRT_UV *)pPckt)->mpTex = DAT_00503a18;
    ((SPRT_UV *)pPckt)->mU = 0;
    ((SPRT_UV *)pPckt)->mV = 0;
    ((SPRT_UV *)pPckt)->mTag1 |= 0x32000;
    ((SPRT_UV *)pPckt)->mF = alpha >> 24;
    entry((classPRIM_OT *)&DAT_004f0800, pPckt, 3);
    DAT_004ecd3c = (SPRT_UV *)pPckt + 1;
}

#endif
