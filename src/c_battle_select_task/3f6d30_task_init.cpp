// Recovered from c_battle_select_task.cpp: task_init at 0x3f6d30, 804 bytes.
// group3 clean C

#ifndef RECOVERED_TASK_INIT_CPP
#define RECOVERED_TASK_INIT_CPP

// classBATTLE_SELECT_TASK::task_init at 0x3f6d30, 804 bytes.
// Resets the game systems for the battle select screen (resources, heap,
// work, VRAM frames, effects, messages, sound and OTs), allocates the
// sprite, then lists every battle in the table whose flag is set in the
// current career slot, with its score and salvo rank. The cursor is reset
// when the number of entries changed; with no entry the selection is 0xff.

struct QWORD {
    unsigned int w[4];
};

struct _BATTLE_SELECT_TBL {
    short Id;                      // +0x0
    short _pad_2[2];
    unsigned short Salvo_id;       // +0x6
    unsigned char _pad_8[8];
};

struct BATTLE_SEL {
    _BATTLE_SELECT_TBL *pBtbl;     // +0x0
    unsigned char _pad_4;
    unsigned char Rank;            // +0x5
    unsigned char _pad_6[2];
    int Score;                     // +0x8
};

struct BATTLE_REC {
    int Score;                     // +0x0
    unsigned char _pad_4;
    unsigned char Flag;            // +0x5
    unsigned char _pad_6[2];
};

struct CAREER {
    unsigned char _pad_0[0x20];
    BATTLE_REC Battle[(0x180 - 0x20) / 8];  // +0x20
};

class classTEX_HANDLE;

class classANM_SPR {
public:
    void init();
    void tex_data_set(classTEX_HANDLE *pTh);
};

class classBATTLE_SELECT_TASK {
public:
    unsigned char mMode;           // +0x0
    unsigned char mStep;           // +0x1
    unsigned char _pad_2[6];
    classANM_SPR *mpSpr;           // +0x8
    unsigned char mTop;            // +0xc
    signed char mCursor;           // +0xd
    signed char mSel_num;          // +0xe
    unsigned char mf;              // +0xf
    signed char mSel_id;           // +0x10
    unsigned char _pad_11;
    unsigned char m12;             // +0x12
    unsigned char m13;             // +0x13
    unsigned char m14;             // +0x14
    unsigned char _pad_15[7];
    BATTLE_SEL mSel[1];            // +0x1c

    void task_init();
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
class classSCREFC { public: void init(); };
class classSHADOW { public: void init(); };
class classEFFANIM { public: void reset(); };
class classMESSAGE { public: int init(unsigned char mode, unsigned int no); };
class classSNDSYS { public: void init(unsigned int mode); };
class classAUDIENCE { public: unsigned char salvo_rank_check(unsigned short id, int score); };

void Dma_ot_init(QWORD *pOt, unsigned int num);

extern classRESOURCE DAT_004bf9c0;
extern classHEAP DAT_004bd6c0;
extern classWORK_MAN DAT_004e69e0;
extern classVRAM DAT_004ecd50;
extern classEFC_SYS DAT_004e7490;
extern classSCREFC DAT_00547280;
extern classSHADOW DAT_00564980;
extern classEFFANIM DAT_00568840;
extern classMESSAGE DAT_004f0830;
extern classSNDSYS DAT_00504cc0;
extern classAUDIENCE DAT_004fe920;
extern unsigned int DAT_004ecd44;
extern unsigned int DAT_004ea16c;
extern unsigned char DAT_004c45b9;
extern unsigned int DAT_004c45c0;
extern unsigned int DAT_004c67e0;
extern QWORD DAT_004c47b0[0x101];
extern QWORD DAT_004c57c0[0x101];
extern QWORD DAT_004c69d0[0x101];
extern QWORD DAT_004c79e0[0x101];
extern unsigned int DAT_00552240;
struct SYS_WORK {
    unsigned char _pad_0[4];
    unsigned char Slot;            // +0x4
};

extern SYS_WORK DAT_004be300;
extern CAREER DAT_00551400[];
extern _BATTLE_SELECT_TBL DAT_00494250[];

void classBATTLE_SELECT_TASK::task_init()
{
    _BATTLE_SELECT_TBL *pBtbl;
    signed char sel_num_tmp;

    pBtbl = DAT_00494250;
    mMode = 1;
    mStep = 0;
    DAT_004bf9c0.init(1);
    DAT_004ecd44 = 0xf85000;
    DAT_004bd6c0.init((void *)0x1c12000, 0x3c9800);
    DAT_004e69e0.init();
    DAT_004ea16c = 0;
    DAT_004ecd50.frame_free(3);
    DAT_004ecd50.frame_init(3);
    DAT_004e7490.game_init();
    DAT_00547280.init();
    DAT_00564980.init();
    DAT_00568840.reset();
    DAT_004f0830.init(1, 3);
    DAT_00504cc0.init(2);
    DAT_00504cc0.init(3);
    DAT_004c45b9 = 0;
    DAT_004c45c0 = 0;
    DAT_004c67e0 = 0;
    Dma_ot_init(DAT_004c47b0, 0x101);
    Dma_ot_init(DAT_004c57c0, 0x101);
    Dma_ot_init(DAT_004c69d0, 0x101);
    Dma_ot_init(DAT_004c79e0, 0x101);
    DAT_00552240 &= ~0x2000000;
    mpSpr = (classANM_SPR *)DAT_004bd6c0.malloc(0xfac, 16);
    if (mpSpr == 0) {
        mMode = 2;
        return;
    }
    mpSpr->init();
    DAT_004bf9c0.demo_data_load(10, 0);
    mpSpr->tex_data_set(DAT_004ecd50.get_tex_handle(3, 0xe23));
    m12 = 0;
    m13 = 0;
    m14 = 0;
    sel_num_tmp = 0;
    while (pBtbl->Id >= 0) {
        if (DAT_00551400[DAT_004be300.Slot].Battle[pBtbl->Id].Flag != 0) {
            mSel[sel_num_tmp].pBtbl = pBtbl;
            mSel[sel_num_tmp].Score = DAT_00551400[DAT_004be300.Slot].Battle[pBtbl->Id].Score;
            mSel[sel_num_tmp].Rank = DAT_004fe920.salvo_rank_check(pBtbl->Salvo_id, mSel[sel_num_tmp].Score);
            sel_num_tmp++;
        }
        pBtbl++;
    }
    if (sel_num_tmp > 0) {
        if (sel_num_tmp != mSel_num) {
            mSel_num = 0;
            mf = 0;
            mCursor = 0;
            mTop = 0;
        }
        mSel_num = sel_num_tmp;
        mSel_id = mSel[mCursor].pBtbl->Id;
    } else {
        mSel_num = 0;
        mf = 0;
        mCursor = 0;
        mTop = 0;
        mSel_id = -1;
    }
}

#endif
