// Recovered from c_system.cpp: init at 0x1e9430, 2680 bytes.
// inline_miner clean C

#ifndef RECOVERED_INIT_CPP
#define RECOVERED_INIT_CPP

// classSYSTEM::init at 0x1e9430, 2680 bytes (c_system.cpp).
// Boot-time set-up of every engine system: thread priority, display, GS,
// random seeds, heaps, the four light/camera tables, IOP modules, sound and
// streams, task stacks, VRAM frames, primitive OTs and the game managers.

#ifndef RECOVERED_SYSTEM_INIT_CPP
#define RECOVERED_SYSTEM_INIT_CPP

#include "include/vu0.h"

class classSAVEDATA { public: void init(); };
class classRANDOM { public: void init(unsigned int seed); };
class classMATH_TBL { public: classMATH_TBL(); };
class classHEAP { public: void init(void *pTop, unsigned int size); };
class classENEMY_MAN { public: void em_flag_init(); };
class classSNDSYS { public: void init(unsigned int mode); };
class classMDR_MAN { public: void init(); };
class classTASK {
public:
    void init();
    void stack_alloc(unsigned int no, unsigned int top, unsigned int size);
    void execute(unsigned char no, void *pFunc);
};
class classVRAM {
public:
    void init();
    void clut_frame_create(unsigned int no, unsigned int adr, unsigned short num);
    void frame_create(unsigned char no, unsigned int adr, unsigned short w, unsigned short psm);
};
class classPRIM_OT { public: void init(unsigned int *pOt, unsigned int num); };
class classCINESCO { public: void init(); };
class classEFC_SYS { public: void init(); };
class classDISPLAY_LIST { public: void init(); };
class classSCENE { public: void init(); };
class classPRINT { public: void init(); };
class classMESSAGE { public: void init(unsigned char mode, unsigned int no); };
class classEVENT { public: void init(); };
class classLIGHT { public: void init(); };
class classPAD { public: void init(); };
class classSUB_TASK { public: void first_init(); };
class classMEMCARD { public: void mcd_sys_init(); };
class classADJ_SCR_MAN;
class classADJ_SCR_LINE { public: void init(classADJ_SCR_MAN *pMan, void *pWork); };
class classCOCKPIT { public: void init(); };

struct LIGHT_ENT {
    short m0;                       // +0
    short m2;                       // +2
    short m4;                       // +4
    unsigned short m6;              // +6
};

struct LIGHT_TBL {
    unsigned char _pad_0[0x138];
    unsigned short mAttr;           // +0x138
    unsigned char _pad_13a[0x148 - 0x13a];
    short mRange[4];                // +0x148
    unsigned char _pad_150[4];
    LIGHT_ENT mEnt[13];             // +0x154
};

class classSYSTEM {
public:
    unsigned char _pad_0[4];
    int mThread_id;                 // +0x4
    unsigned char _pad_8[3];
    unsigned char mB;               // +0xb
    int mC;                         // +0xc
    unsigned char _pad_10[0x28 - 0x10];
    int m28;                        // +0x28
    int m2c;                        // +0x2c
    int m30[6];                     // +0x30
    int m48[6];                     // +0x48
    unsigned char _pad_60[0x68 - 0x60];
    unsigned int mOt0[(0x2068 - 0x68) / 4];     // +0x68
    unsigned int mOt1[16];          // +0x2068
    unsigned int mOt2[16];          // +0x20a8
    unsigned int mOt3[16];          // +0x20e8
    unsigned char _pad_2128[0x2370 - 0x2128];
    unsigned long mGs_reg;          // +0x2370
    unsigned char _pad_2378[4];
    classHEAP mHeap;                // +0x237c
    unsigned char _pad_237d[0x23b0 - 0x237d];
    classDISPLAY_LIST mDisp_list;   // +0x23b0
    unsigned char _pad_23b1[0x2bf4 - 0x23b1];
    int m2bf4;                      // +0x2bf4
    int m2bf8;                      // +0x2bf8
    unsigned char _pad_2bfc[0x2c04 - 0x2bfc];
    unsigned int m2c04;             // +0x2c04
    unsigned int m2c08;             // +0x2c08

    void init();
    void change_display_mode(int mode);
    void wbuf_make_init_tag(short x, short w, short h, short a, short b, short c);
    void init_gs_reg();
};

extern "C" int FUN_0010ebd0(void);
extern "C" void FUN_0010eb70(int id, int pri);
extern "C" void FUN_00101f30(int);
extern "C" void FUN_00103ce8(void);
extern "C" void FUN_00100568(void);
extern "C" void FUN_00109790(void);
extern "C" void FUN_001122a0(int);
extern "C" void FUN_001206b8(int);
extern "C" void FUN_00121110(int);
extern "C" void FUN_001119c8(void *);
extern "C" int FUN_00118410(void *);
extern "C" int FUN_001183c0(void);
extern "C" void FUN_00120bb8(int);
extern "C" void FUN_00116f90(void);
extern "C" void FUN_00117670(void);
extern "C" void FUN_00113e00(void);
extern "C" int sceSifLoadModule(const char *path, int arglen, const char *args);
extern "C" void memset(void *, int, unsigned int);
extern "C" void open(classPAD *, int, int, int);
extern "C" void FUN_0032c080(void *);
extern "C" void Dvd_CreateCmsThread(void *pStack, unsigned int size);
void ClearVRAM(unsigned char, unsigned char, unsigned char, unsigned char);
int Cms_OpenStream(unsigned char no, unsigned char *pBuf, unsigned int size);
void Pad_custom(int port, unsigned int mode);

extern int DAT_00524658;
extern classSAVEDATA DAT_00551c00;
extern unsigned char DAT_00551402;
extern unsigned char DAT_004be200[];
extern unsigned char DAT_004be2d8;
extern unsigned short DAT_004be2ee;
extern unsigned short DAT_004be2f0;
extern unsigned short DAT_004be2f2;
extern float DAT_004be570[4][4];
extern unsigned int DAT_004ea168;
extern unsigned int DAT_004ec270;
extern unsigned int DAT_004ec274;
extern unsigned int DAT_004ec278;
extern classRANDOM DAT_00544840;
extern classHEAP DAT_004bd6c0;
extern classHEAP DAT_004bd6f0;
extern short DAT_004be348;
extern short DAT_004be34a;
extern short DAT_004be34c;
extern short DAT_004be34e;
extern short DAT_004be3d0;
extern short DAT_004be3d2;
extern short DAT_004be3d4;
extern short DAT_004be3d6;
extern short DAT_004be458;
extern short DAT_004be45a;
extern short DAT_004be45c;
extern short DAT_004be45e;
extern short DAT_004be4e0;
extern short DAT_004be4e2;
extern short DAT_004be4e4;
extern short DAT_004be4e6;
extern short DAT_004be55a;
extern unsigned char DAT_004be2fc;
extern classENEMY_MAN DAT_004e7ce0;
extern char DAT_0049e8e0[];
extern char DAT_0049e920[];
extern char DAT_0049e940[];
extern char DAT_0049e960[];
extern char DAT_0049e970[];
extern char DAT_0049e990[];
extern char DAT_0049e9b0[];
extern char DAT_0049e9d0[];
extern char DAT_0049e9f0[];
extern char DAT_0049ea10[];
extern char DAT_0049ea30[];
extern classSNDSYS DAT_00504cc0;
extern int DAT_004be2d0;
extern int DAT_004be2d4;
extern classMDR_MAN DAT_004b1bf8 __attribute__((section(".sdata")));
extern classTASK DAT_004bd720;
extern classVRAM DAT_004ecd50;
extern classPRIM_OT DAT_004f07f0;
extern classPRIM_OT DAT_004f0800;
extern classPRIM_OT DAT_004f0810;
extern classPRIM_OT DAT_004f0820;
extern classCINESCO DAT_004b1c20 __attribute__((section(".sdata")));
extern classEFC_SYS DAT_004e7490;
extern classSCENE DAT_004d3610;
extern classPRINT DAT_004c3520;
extern classMESSAGE DAT_004f0830;
extern classEVENT DAT_0053e080;
extern classLIGHT DAT_00503b80;
extern classPAD DAT_004bc400;
extern classSUB_TASK DAT_00550140;
extern classMEMCARD DAT_004be5b0;
extern classADJ_SCR_LINE DAT_004bd8c0;
extern unsigned char DAT_004c8a60[];
extern classCOCKPIT DAT_004ff610;

extern unsigned char DAT_01ff8000[];
#define STACK_END ((unsigned int)DAT_01ff8000)

static inline unsigned char light_kind(unsigned short attr)
{
    int k = (attr >> 4) & 0xf;
    unsigned char b = 1;

    if (k != 0 && k != 3)
        b = 0;
    return b ? 0 : (k == 1 ? 1 : 2);
}

void classSYSTEM::init()
{
    int i;
    int j;

    mThread_id = FUN_0010ebd0();
    FUN_0010eb70(mThread_id, 5);
    DAT_00524658 = -1;
    DAT_00551c00.init();
    FUN_00101f30(1);
    FUN_00103ce8();
    FUN_00100568();
    ClearVRAM(0, 0, 0, 0);
    change_display_mode(DAT_00551402);
    wbuf_make_init_tag(0, 512, DAT_00551402 == 1 ? 224 : 256, 2, 49, 1);
    init_gs_reg();
    m2bf8 = 0;
    *(int *)((unsigned char *)this + 96) = 0;
    *(int *)((unsigned char *)this + 92) = 0;
    *(int *)((unsigned char *)this + 88) = 0;
    mC = 0;
    m2bf4 = 0;
    m2c = 0;
    m28 = 0;
    *(int *)((unsigned char *)this + 68) = 0;
    *(int *)((unsigned char *)this + 48) = 0;
    *(int *)((unsigned char *)this + 72) = 0;
    *(int *)((unsigned char *)this + 52) = 0;
    *(int *)((unsigned char *)this + 76) = 0;
    *(int *)((unsigned char *)this + 56) = 0;
    *(int *)((unsigned char *)this + 80) = 0;
    *(int *)((unsigned char *)this + 60) = 0;
    *(int *)((unsigned char *)this + 84) = 0;
    *(int *)((unsigned char *)this + 64) = 0;
    mB = 0;
    memset(DAT_004be200, 0, 944);
    DAT_004be2d8 = 0;
    DAT_004be2ee = 0xffff;
    DAT_004be2f0 = 0xffff;
    DAT_004be2f2 = 0xffff;
    sceVu0UnitMatrix(DAT_004be570);
    DAT_004ea168 |= 0x8000000;
    mGs_reg = (6UL << 32) | 0x64020078;
    DAT_004ec270 = 0x873ca9e4;
    DAT_004ec274 = 0x873ca9e4;
    DAT_004ec278 = 0x873ca9e4;
    DAT_00544840.init(2003);
    classMATH_TBL math_tbl;
    FUN_00109790();
    mHeap.init((void *)0x6b8000, 0xf0000);
    DAT_004bd6c0.init((void *)0x1c12000, 0x3c9800);
    DAT_004bd6f0.init((void *)0xa90000, 0xa0000);
    m2c04 = 0xf85000;
    m2c08 = 0x1c12000;
    m2c04 = 0xf85000;
    DAT_004be34a = 2048;
    DAT_004be348 = 2048;
    DAT_004be34e = 2048;
    DAT_004be34c = 2048;
    DAT_004be3d2 = 2048;
    DAT_004be3d0 = 2048;
    DAT_004be3d6 = 2048;
    DAT_004be3d4 = 2048;
    DAT_004be45a = 2048;
    DAT_004be458 = 2048;
    DAT_004be45e = 2048;
    DAT_004be45c = 2048;
    DAT_004be4e2 = 2048;
    DAT_004be4e0 = 2048;
    DAT_004be4e6 = 2048;
    DAT_004be4e4 = 2048;
    for (j = 0; j < 4; j++) {
        LIGHT_TBL *pTbl = (LIGHT_TBL *)(DAT_004be200 + j * 136);

        for (i = 0; i < 13; i++) {
            pTbl->mEnt[i].m0 = -1;
            pTbl->mEnt[i].m2 = 0;
            pTbl->mEnt[i].m6 = 0xffff;
        }
        if (light_kind(pTbl->mAttr) == 1) {
            pTbl->mEnt[12].m0 = DAT_004be55a;
            pTbl->mEnt[12].m2 = 0;
            pTbl->mEnt[12].m6 = 0xffff;
        }
    }
    DAT_004be2fc = 1;
    DAT_004e7ce0.em_flag_init();
    FUN_001122a0(0);
    FUN_001206b8(0);
    FUN_00121110(2);
    FUN_001119c8(DAT_0049e8e0);
    while (!FUN_00118410(DAT_0049e920))
        ;
    while (!FUN_001183c0())
        ;
    FUN_001122a0(0);
    FUN_001206b8(0);
    FUN_00121110(2);
    FUN_00120bb8(0);
    FUN_00116f90();
    FUN_00117670();
    FUN_00113e00();
    while (sceSifLoadModule(DAT_0049e940, 0, DAT_0049e960) < 0)
        ;
    while (sceSifLoadModule(DAT_0049e970, 0, DAT_0049e960) < 0)
        ;
    while (sceSifLoadModule(DAT_0049e990, 0, DAT_0049e960) < 0)
        ;
    while (sceSifLoadModule(DAT_0049e9b0, 0, DAT_0049e960) < 0)
        ;
    while (sceSifLoadModule(DAT_0049e9d0, 0, DAT_0049e960) < 0)
        ;
    while (sceSifLoadModule(DAT_0049e9f0, 0, DAT_0049e960) < 0)
        ;
    while (sceSifLoadModule(DAT_0049ea10, 0, DAT_0049e960) < 0)
        ;
    while (sceSifLoadModule(DAT_0049ea30, 0, DAT_0049e960) < 0)
        ;
    DAT_00504cc0.init(0);
    DAT_004be2d0 = Cms_OpenStream(0, 0, 0);
    DAT_004be2d4 = Cms_OpenStream(2, (unsigned char *)0xba0000, 0xc0000);
    DAT_00504cc0.init(1);
    DAT_004b1bf8.init();
    DAT_004bd720.init();
    memset((void *)(STACK_END - 0x1c00 ), 0, 0x1c00);
    memset((void *)(STACK_END - 0x11800 ), 0, 0xfc00);
    memset((void *)(STACK_END - 0x13400 ), 0, 0x1c00);
    memset((void *)(STACK_END - 0x15000 ), 0, 0x1c00);
    memset((void *)(STACK_END - 0x16c00 ), 0, 0x1c00);
    DAT_004bd720.stack_alloc(0, (STACK_END - 0x1c00), 0x1c00);
    DAT_004bd720.stack_alloc(1, (STACK_END - 0x11800), 0xfc00);
    DAT_004bd720.stack_alloc(2, (STACK_END - 0x13400), 0x1c00);
    DAT_004bd720.stack_alloc(3, (STACK_END - 0x15000), 0x1c00);
    DAT_004bd720.stack_alloc(4, (STACK_END - 0x16c00), 0x1c00);
    DAT_004ecd50.init();
    DAT_004ecd50.clut_frame_create(0, 7424, 160);
    DAT_004ecd50.clut_frame_create(2, 7584, 304);
    DAT_004ecd50.clut_frame_create(3, 7888, 16);
    DAT_004ecd50.clut_frame_create(1, 7904, 16);
    DAT_004ecd50.clut_frame_create(4, 7920, 12);
    DAT_004ecd50.frame_create(0, 7936, 1728, 0);
    DAT_004ecd50.frame_create(1, 5632, 1792, 0);
    DAT_004ecd50.frame_create(3, 10496, 5888, 2);
    DAT_004ecd50.frame_create(4, 3840, 1792, 2);
    DAT_004ecd50.frame_create(5, 3840, 1792, 2);
    DAT_004ecd50.frame_create(6, 3840, 1792, 2);
    DAT_004ecd50.frame_create(7, 3840, 1792, 2);
    DAT_004ecd50.frame_create(8, 3840, 1792, 4);
    DAT_004ecd50.frame_create(9, 3840, 1792, 3);
    DAT_004ecd50.frame_create(2, 9664, 832, 1);
    *(volatile int *)0x10000010 = 139;
    DAT_004f07f0.init(mOt0, 1024);
    DAT_004f0800.init(mOt1, 8);
    DAT_004f0810.init(mOt2, 8);
    DAT_004f0820.init(mOt3, 8);
    DAT_004b1c20.init();
    DAT_004e7490.init();
    mDisp_list.init();
    DAT_004d3610.init();
    DAT_004c3520.init();
    DAT_004f0830.init(0, 3);
    DAT_0053e080.init();
    DAT_00503b80.init();
    DAT_004bc400.init();
    Pad_custom(0, 0);
    Pad_custom(1, 0);
    Pad_custom(2, 0);
    Pad_custom(3, 0);
    DAT_00550140.first_init();
    open(&DAT_004bc400, 0, 0, 0);
    open(&DAT_004bc400, 1, 1, 0);
    open(&DAT_004bc400, 2, 2, 0);
    open(&DAT_004bc400, 3, 3, 0);
    open(&DAT_004bc400, 4, 4, 0);
    DAT_004be5b0.mcd_sys_init();
    DAT_004bd8c0.init((classADJ_SCR_MAN *)DAT_004c8a60, 0);
    DAT_004ff610.init();
    DAT_004bd720.execute(1, (void *)FUN_0032c080);
    Dvd_CreateCmsThread((void *)(STACK_END - 0x1a800), 0x2000);
}

#endif

#endif
