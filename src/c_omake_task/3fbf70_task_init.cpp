// Recovered from c_omake_task.cpp: task_init at 0x3fbf70, 912 bytes.
// omake menu init; sibling of battle_select task_init 0x3f6d30; explicit case 0 keeps the jump table

// classOMAKE_TASK::task_init  0x3fbf70  (912 bytes)
// Resets the game systems for the extras (omake) menu, allocates the
// sprite and loads its textures, works out which of the six extra items
// are unlocked, and picks the starting page from the request number.

#ifndef RECOVERED_TASK_INIT_CPP
#define RECOVERED_TASK_INIT_CPP

struct QWORD {
    unsigned int w[4];
};

class classTEX_HANDLE;

class classANM_SPR {
public:
    void init();
    void tex_data_set(classTEX_HANDLE *pTh);
};

class classRESOURCE {
public:
    void init(unsigned char mode);
    void demo_data_load(unsigned char no, unsigned char mode);
};
class classHEAP {
public:
    void init(void *pTop, unsigned int size);
    void *malloc(unsigned int size, int align);
};
class classWORK_MAN { public: void init(); };
class classVRAM {
public:
    void frame_free(unsigned char no);
    void frame_init(unsigned char no);
    classTEX_HANDLE *get_tex_handle(unsigned char no, unsigned int id);
};
class classEFC_SYS { public: void game_init(); };
class classEFFANIM { public: void reset(); };
class classMESSAGE { public: int init(unsigned char mode, unsigned int no); };
class classSNDSYS { public: void init(unsigned int mode); };

void Dma_ot_init(QWORD *pOt, unsigned int num);

struct OMAKE_TBL {
    short mFlag_no;
    short _pad_2[3];
};

struct CAREER_FLAG {
    unsigned char _pad_0[24];
    unsigned int mFlag[1];          // +0x18
};

struct SYS_FLAG {
    unsigned char _pad_0[868];
    unsigned int mFlag[1];          // +0x364
};

class classOMAKE_TASK {
public:
    unsigned char mRno0;            // +0x0
    unsigned char mRno1;            // +0x1
    unsigned char mRno2;            // +0x2
    unsigned char mRno3;            // +0x3
    unsigned char _pad_4[4020];
    classANM_SPR *mpSpr;            // +0xfb8
    unsigned char mMenu;            // +0xfbc
    unsigned char mfbd;             // +0xfbd
    unsigned short mOpen;           // +0xfbe
    unsigned char mfc0;             // +0xfc0
    unsigned char mfc1;             // +0xfc1
    unsigned char mfc2;             // +0xfc2
    unsigned char mfc3;             // +0xfc3
    unsigned char mfc4;             // +0xfc4
    unsigned char mfc5;             // +0xfc5
    unsigned char mfc6;             // +0xfc6

    void task_init();
};

extern classRESOURCE DAT_004bf9c0;
extern classHEAP DAT_004bd6c0;
extern classWORK_MAN DAT_004e69e0;
extern classVRAM DAT_004ecd50;
extern classEFC_SYS DAT_004e7490;
extern classEFFANIM DAT_00568840;
extern classMESSAGE DAT_004f0830;
extern classSNDSYS DAT_00504cc0;
extern unsigned int DAT_004ecd44;
extern unsigned int DAT_004ea16c;
extern unsigned char DAT_004c45b9;
extern unsigned int DAT_004c45c0;
extern unsigned int DAT_004c67e0;
extern QWORD DAT_004c47b0[0x101];
extern QWORD DAT_004c57c0[0x101];
extern QWORD DAT_004c69d0[0x101];
extern QWORD DAT_004c79e0[0x101];
extern OMAKE_TBL DAT_00494bb0[];
extern CAREER_FLAG DAT_00551400;
extern SYS_FLAG DAT_004be200;
extern unsigned char DAT_004be318;

#define FLAG_ON(arr, no) ((arr)[(unsigned int)(no) >> 5] & (1 << ((no) & 31)))

void classOMAKE_TASK::task_init()
{
    int i;

    mRno0 = 0;
    mRno1 = 0;
    mRno2 = 0;
    mRno3 = 0;
    DAT_004bf9c0.init(1);
    DAT_004ecd44 = 0xf85000;
    DAT_004bd6c0.init((void *)0x1c12000, 0x3c9800);
    DAT_004e69e0.init();
    DAT_004ea16c = 0;
    DAT_004e7490.game_init();
    DAT_00504cc0.init(2);
    DAT_00504cc0.init(4);
    DAT_004c45b9 = 0;
    DAT_004c45c0 = 0;
    DAT_004c67e0 = 0;
    Dma_ot_init(DAT_004c47b0, 0x101);
    Dma_ot_init(DAT_004c57c0, 0x101);
    Dma_ot_init(DAT_004c69d0, 0x101);
    Dma_ot_init(DAT_004c79e0, 0x101);
    mpSpr = (classANM_SPR *)DAT_004bd6c0.malloc(0xfac, 16);
    if (mpSpr == 0) {
        mRno0 = 2;
        return;
    }
    DAT_00568840.reset();
    DAT_004f0830.init(1, 3);
    mpSpr->init();
    DAT_004ecd50.frame_free(3);
    DAT_004ecd50.frame_init(3);
    DAT_004bf9c0.demo_data_load(12, 0);
    mpSpr->tex_data_set(DAT_004ecd50.get_tex_handle(3, 0x1023));
    mOpen = 0;
    for (i = 0; i < 6; i++) {
        if (!(mOpen & 0x8000) && FLAG_ON(DAT_00551400.mFlag, DAT_00494bb0[i].mFlag_no))
            mOpen |= 0x8000;
        if (FLAG_ON(DAT_004be200.mFlag, DAT_00494bb0[i].mFlag_no))
            mOpen |= (unsigned short)(1 << i);
    }
    mfbd = 0;
    mfc0 = 0;
    mfc1 = 0;
    mfc2 = 0;
    mfc3 = 0;
    mfc4 = 0;
    mfc5 = 0;
    mfc6 = 0;
    switch (DAT_004be318) {
    case 1:
        mRno0 = 1;
        mRno1 = 1;
        mRno2 = 2;
        mRno3 = 0;
        mMenu = mRno2 - 1;
        break;
    case 3:
        mRno0 = 1;
        mRno1 = 1;
        mRno2 = 4;
        mRno3 = 0;
        mMenu = mRno2 - 1;
        break;
    case 2:
        mRno0 = 1;
        mRno1 = 1;
        mRno2 = 3;
        mRno3 = 0;
        mMenu = mRno2 - 1;
        break;
    case 4:
        mRno0 = 1;
        mRno1 = 1;
        mRno2 = 5;
        mRno3 = 0;
        mMenu = mRno2 - 1;
        break;
    case 5:
        mRno0 = 1;
        mRno1 = 1;
        mRno2 = 6;
        mRno3 = 0;
        mMenu = mRno2 - 1;
        break;
    case 0:
    default:
        mRno0 = 1;
        mRno1 = 0;
        mRno2 = 0;
        mRno3 = 0;
        mMenu = 0;
        break;
    }
}

#endif
