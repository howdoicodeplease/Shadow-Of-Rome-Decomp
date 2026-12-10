// Recovered from c_game_task.cpp: task_init at 0x143dd0, 888 bytes.
// exact; scene_skip inline gives the a1->s1 copy

#ifndef RECOVERED_TASK_INIT_CPP
#define RECOVERED_TASK_INIT_CPP

// classGAME_TASK::task_init (0x143dd0): resets the game task, the system
// flags and every game subsystem, then picks the scene number.

class QWORD { public: unsigned int w[4]; };
class classRESOURCE { public: void init(unsigned char); };
class classHEAP { public: void init(void *, unsigned int); };
class classWORK_MAN { public: void init(); void work_clear(); };
class classSNDSYS { public: void init(unsigned int); };
class classMESSAGE { public: int init(unsigned char, unsigned int); };
class classOM_COLOR { public: void init(); };
class classEFC_COLOR { public: void init(); };
class classMESS_SEQ { public: int seq_init(); };
class classSUB_TASK { public: void init(); };
class classWATER_CTRL { public: void init(); };
class classLIGHT { public: void area_init(); };
class classSCREFC { public: void init(); };
class classSHADOW_CTRL { public: void init(); };
class classSHADOW { public: void init(); };
class classEFFANIM { public: void reset(); };

class EVENT_SCRIPT_TBL {
public:
    unsigned char _pad[6];
    short m6;
};

class classSAVEDATA {
public:
    unsigned char _pad0[0x908];
    unsigned char m908[32];
    unsigned char m928[32];
    unsigned char m948[8];
    unsigned char _pad950[0xa6c - 0x950];
    unsigned short ma6c;
    unsigned short ma6e;
    unsigned char _pada70[0xf30 - 0xa70];
    unsigned short mf30;

    void Load_SaveData();
    unsigned short get_scene_no(unsigned short);
    void set_scene_no(unsigned short, unsigned short);
};

class classGLOBAL {
public:
    unsigned char _pad0[0xe0];
    short me0;
    short me2;
    short me4;
    unsigned char _pade6[2];
    unsigned short me8;
    unsigned char _padea[4];
    unsigned short mee;
    unsigned char _padf0[4];
    unsigned char mf4;
    unsigned char _padf5[8];
    unsigned char mfd;
};

class classSYSTEM {
public:
    unsigned int mVsync_flg;
    int mThread_id;
    unsigned char Dummy;
    unsigned char mFrame_fin_flg;
    unsigned char mWb_id;
    unsigned char mBg_type;
    unsigned int mTimer;
    unsigned int mTask_status_back[6];
    unsigned int mSystem_flg;
    unsigned int mStatus_flg;
    unsigned int mStop_flg[5];
    unsigned int mStop_set[5];
};

class classTASK_MODULE {
public:
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    unsigned char mCnt0;
    unsigned char mCnt1;
    unsigned char mCnt2;
    unsigned char mCnt3;
};

class classSCR {
public:
    void *mpModel;
    unsigned char _pad4[0x1f0 - 4];
    QWORD mScr_ot[2][257];
    unsigned int mPoint_light_num;
    unsigned int Ot_lv;
    unsigned char _pad8_8[8];
};

class classGAME_TASK : public classTASK_MODULE {
public:
    unsigned char mExit_flag;
    unsigned char mScr_num;
    unsigned char _pad1_6[6];
    classSCR mSw[2];
    unsigned char mTex_info[72];
    unsigned char mResource_set_flag;
    unsigned char mWorld_init_flag;

    void task_init();
};

extern "C" void *memset(void *, int, unsigned int);
void Dma_ot_init(QWORD *, unsigned int);
EVENT_SCRIPT_TBL *Search_event_prc_tbl_d(short, short);

extern classGLOBAL Global;
extern classSYSTEM System;
extern unsigned int DAT_004ecd44;
extern classRESOURCE DAT_004bf9c0;
extern classHEAP DAT_004bd6c0;
extern classWORK_MAN DAT_004e69e0;
extern classSNDSYS DAT_00504cc0;
extern classSAVEDATA Savedata;
extern classMESSAGE DAT_004f0830;
extern classOM_COLOR DAT_00551110;
extern classEFC_COLOR DAT_00568f50;
extern classMESS_SEQ DAT_004f57d0;
extern classSUB_TASK DAT_00550140;
extern classWATER_CTRL DAT_0055f7d0;
extern classLIGHT DAT_00503b80;
extern classSCREFC DAT_00547280;
extern classSHADOW_CTRL DAT_00568960;
extern classSHADOW DAT_00564980;
extern classEFFANIM DAT_00568840;

static inline short scene_skip(short no)
{
    EVENT_SCRIPT_TBL *pTbl;
    unsigned short lim = Savedata.mf30;
    short area = Global.me8;
    short scene_no = no;

    if (scene_no >= 0) {
        pTbl = Search_event_prc_tbl_d(area, scene_no);
        while (pTbl != 0) {
            if (pTbl->m6 < 0 || (short)lim < pTbl->m6)
                break;
            scene_no++;
            pTbl = Search_event_prc_tbl_d(area, scene_no);
        }
    }
    return scene_no;
}

void classGAME_TASK::task_init()
{
    short scene_no;
    int i;

    mResource_set_flag = 0;
    if ((unsigned char)(Global.mee >> 4) != (unsigned char)(Global.me8 >> 4)) {
        mWorld_init_flag = 1;
    }
    System.mBg_type = 0;
    for (i = 0; i < 5; i++) {
        System.mStop_set[i] = 0;
        System.mStop_flg[i] = 0;
    }
    System.mSystem_flg &= ~0x4000000;
    System.mSystem_flg &= ~0x800;
    System.mSystem_flg &= ~0x400;
    mRno0 = 1;
    mRno1 = 0;
    mRno2 = 0;
    mRno3 = 0;
    mExit_flag = 0;
    DAT_004bf9c0.init(1);
    System.mStatus_flg = 0;
    DAT_004ecd44 = 0xf85000;
    DAT_004bd6c0.init((void *)0x1c12000, 0x3c9800);
    DAT_004e69e0.init();
    DAT_004e69e0.work_clear();
    DAT_00504cc0.init(2);
    DAT_00504cc0.init(4);
    Global.mfd = 0;
    Dma_ot_init(mSw[0].mScr_ot[0], 257);
    Dma_ot_init(mSw[0].mScr_ot[1], 257);
    Dma_ot_init(mSw[1].mScr_ot[0], 257);
    Dma_ot_init(mSw[1].mScr_ot[1], 257);
    memset(Savedata.m948, 0, 8);
    memset(Savedata.m908, 0, 32);
    memset(Savedata.m928, 0, 32);
    Savedata.ma6c = Global.me8;
    Savedata.ma6e = Global.mf4;
    Savedata.Load_SaveData();
    scene_no = scene_skip(Savedata.get_scene_no(Global.me8));
    Global.me0 = scene_no;
    Savedata.set_scene_no(Global.me8, scene_no);
    Global.me4 = -1;
    Global.me2 = -1;
    DAT_004f0830.init(1, 3);
    DAT_00551110.init();
    DAT_00568f50.init();
    DAT_004f57d0.seq_init();
    DAT_00550140.init();
    DAT_0055f7d0.init();
    DAT_00503b80.area_init();
    DAT_00547280.init();
    DAT_00568960.init();
    DAT_00564980.init();
    DAT_00568840.reset();
}

#endif
