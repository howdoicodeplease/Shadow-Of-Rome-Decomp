// Recovered from c_gameover_task.cpp: move_direct at 0x2f5f30, 736 bytes.
// big10 clean C

#ifndef RECOVERED_MOVE_DIRECT_CPP
#define RECOVERED_MOVE_DIRECT_CPP

// classGAMEOVER_TASK::move_direct at 0x2f5f30: game over direction, white flash
// tile and the logo sprite.

class classBGM_TASK;
class classFADE_TASK;
class classSYSTEM;
class classPRIM_OT;
class classVRAM;
class classTEX_HANDLE;

class classGAMEOVER_TASK {
public:
    unsigned char m0;               // +0x0
    unsigned char m1;               // +0x1
    unsigned char mRno1;            // +0x2
    unsigned char mRno2;            // +0x3
    unsigned char _pad_4[10];
    short m0e;                      // +0xe
    void move_direct(void);
};

struct TILE_WH {
    unsigned int mTag;              // +0x0
    unsigned int mAttr;             // +0x4
    unsigned int mRgba;             // +0x8
    unsigned char _pad_c[3];
    unsigned char mFix;             // +0xf
    unsigned int mXy;               // +0x10
    unsigned int mZ;                // +0x14
    unsigned int mWh;               // +0x18
};

struct SPRT_UV {
    unsigned int mTag;              // +0x0
    unsigned int mAttr;             // +0x4
    unsigned int mRgba;             // +0x8
    unsigned char _pad_c[3];
    unsigned char mFix;             // +0xf
    classTEX_HANDLE *mpTex;         // +0x10
    short mU;                       // +0x14
    short mV;                       // +0x16
    unsigned int mUv0;              // +0x18
    unsigned int mXy0;              // +0x1c
    unsigned int mUv1;              // +0x20
    unsigned int mZ;                // +0x24
    unsigned int mXy1;              // +0x28
};

extern unsigned int DAT_004bd318;
extern char DAT_00555680;
extern char DAT_00503b40;
extern char DAT_004ea140;
extern char DAT_004f0800;
extern char DAT_004ecd50;

#define BGM ((classBGM_TASK *)&DAT_00555680)
#define FADE ((classFADE_TASK *)&DAT_00503b40)
#define SYSTEM ((classSYSTEM *)&DAT_004ea140)
#define PRIM_OT ((classPRIM_OT *)&DAT_004f0800)
#define VRAM ((classVRAM *)&DAT_004ecd50)

extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" void bgm_play_end_all(classBGM_TASK *, float, int);
extern "C" int bgm_play_ck_all(classBGM_TASK *);
extern "C" void secall_clear(int);
extern "C" int fade_out(classFADE_TASK *, unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
extern "C" unsigned int fade_check(classFADE_TASK *);
extern "C" void *packet_malloc(classSYSTEM *, unsigned int);
extern "C" void entry(classPRIM_OT *, void *, unsigned int);
extern "C" classTEX_HANDLE *get_tex_handle(classVRAM *, unsigned char, unsigned int);

void classGAMEOVER_TASK::move_direct(void)
{
    unsigned char alpha;
    unsigned int rgba;
    TILE_WH *pTile;
    SPRT_UV *pPrim;
    classTEX_HANDLE *pTex;

    alpha = 4;
    rgba = 0x30ffffff;
    switch (mRno1) {
    case 0:
        mRno1++;
        m0e = 180;
        se_call(0x08170c00, (unsigned int)this, 0, 0, 0, 0);
        bgm_play_end_all(BGM, 1.0f, 1);
    case 1:
        if (!bgm_play_ck_all(BGM)) mRno1++;
        break;
    case 2:
        m0e--;
        if (m0e < 120) {
            alpha = 16;
            rgba = 0x80ffffff;
        }
        if (m0e < 0 || (DAT_004bd318 & 1)) mRno1 = 3;
        break;
    case 3:
        mRno1 = 4;
        m0e = 0;
        secall_clear(1);
        fade_out(FADE, 20, 0, 0, 255, 0xfffffd);
        break;
    case 4:
        if (!fade_check(FADE)) {
            m1 = 3;
            mRno1 = 0;
            mRno2 = 0;
        }
        break;
    }

    pTile = (TILE_WH *)packet_malloc(SYSTEM, 32);
    if (pTile) {
        pTile->mTag = 0x80000000;
        pTile->mAttr = 0x18180246;
        pTile->mAttr |= 0x32000;
        pTile->mFix = alpha;
        pTile->mRgba = rgba;
        pTile->mXy = 0x79007000;
        pTile->mZ = 0xfffffc;
        pTile->mWh = 0x1c002000;
        entry(PRIM_OT, pTile, 2);
    }
    if ((pPrim = (SPRT_UV *)packet_malloc(SYSTEM, 48))) {
        pTex = get_tex_handle(VRAM, 2, 531);
        if (pTex) {
            pPrim->mTag = 0x80000000;
            pPrim->mAttr = 0x20280356;
            pPrim->mpTex = pTex;
            pPrim->mU = 0;
            pPrim->mV = 0;
            pPrim->mAttr |= 0x32000;
            pPrim->mFix = 32;
            pPrim->mRgba = 0x30808080;
            pPrim->mUv1 = 0x7f407800;
            pPrim->mZ = 0xfffffc;
            pPrim->mXy1 = 0x03801000;
            pPrim->mUv0 = 0;
            pPrim->mXy0 = 0x03700ff0;
            entry(PRIM_OT, pPrim, 2);
        }
    }
}

#endif
