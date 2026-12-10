// Recovered from c_title_task.cpp: task_init at 0x13fc30, 1096 bytes.
// pad mask arrays cleared by two 5-iteration loops (b50 unrolls, addresses CSE'd into s-regs)

// classTITLE_TASK::task_init at 0x13fc30, 1096 bytes.

#ifndef RECOVERED_TASK_INIT_CPP
#define RECOVERED_TASK_INIT_CPP

struct QWORD {
    unsigned int w[4];
};

class classANM_SPR {
public:
    void init();
};
class classTASK {
public:
    unsigned int status(unsigned int no);
    void kill(unsigned char no);
};
class classRESOURCE {
public:
    void init(unsigned char mode);
    int player_resource_free();
    void title_data_load();
};
class classHEAP {
public:
    void init(void *pTop, unsigned int size);
    void *malloc(unsigned int size, int align);
};
class classWORK_MAN { public: void init(); void work_clear(); };
class classVRAM {
public:
    void frame_free(unsigned char no);
    void frame_init(unsigned char no);
};
class classEFC_SYS { public: void game_init(); };
class classMESS_SEQ { public: int seq_init(); };
class classSCREFC { public: void init(); };
class classWATER_CTRL { public: void init(); };
class classLIGHT { public: void area_init(); };
class classSHADOW_CTRL { public: void init(); };
class classSHADOW { public: void init(); };
class classEFFANIM { public: void reset(); };
class classMESSAGE { public: int init(unsigned char mode, unsigned int no); };
class classSUB_TASK { public: void init(); };
class classSNDSYS { public: void init(unsigned int mode); };
class classSNDDRV { public: void set_mastervol(int, int, int); };
class classBGM_TASK { public: void set_bgm_volume(unsigned char); };
class classFADE_TASK { public: int fade_in(unsigned short, unsigned int, unsigned int, unsigned char, unsigned int); };

class classTITLE_TASK {
public:
    unsigned char mMode;           // +0x0
    unsigned char mStep;           // +0x1
    unsigned char m2;
    unsigned char m3;
    unsigned char _pad_4[4];
    classANM_SPR *mpSpr0;          // +0x8
    classANM_SPR *mpSpr1;          // +0xc
    unsigned char _pad_10[4];
    unsigned int m14;
    unsigned int m18;
    void task_init();
    void game_sys_init(unsigned char);
};

void Dma_ot_init(QWORD *pOt, unsigned int num);

extern classTASK DAT_004bd720;
extern classRESOURCE DAT_004bf9c0;
extern classHEAP DAT_004bd6c0;
extern classHEAP DAT_004bd6f0;
extern classWORK_MAN DAT_004e69e0;
extern classVRAM DAT_004ecd50;
extern classEFC_SYS DAT_004e7490;
extern classMESS_SEQ DAT_004f57d0;
extern classSCREFC DAT_00547280;
extern classWATER_CTRL DAT_0055f7d0;
extern classLIGHT DAT_00503b80;
extern classSHADOW_CTRL DAT_00568960;
extern classSHADOW DAT_00564980;
extern classEFFANIM DAT_00568840;
extern classMESSAGE DAT_004f0830;
extern classSUB_TASK DAT_00550140;
extern classSNDSYS DAT_00504cc0;
extern classSNDDRV DAT_00504cc0_drv;
extern classFADE_TASK DAT_00503b40;
extern classBGM_TASK DAT_00555680;
extern unsigned int DAT_004ecd44;
extern unsigned int DAT_004ea168;
extern int DAT_004ea170[5];
extern int DAT_004ea184[5];
extern unsigned int DAT_004ea16c;
extern unsigned char DAT_004ea14b;
extern unsigned char DAT_004c45b9;
extern unsigned int DAT_004c45c0;
extern unsigned int DAT_004c67e0;
extern QWORD DAT_004c47b0[0x101];
extern QWORD DAT_004c57c0[0x101];
extern QWORD DAT_004c69d0[0x101];
extern QWORD DAT_004c79e0[0x101];
extern unsigned char DAT_004be2d8;
extern unsigned char DAT_004668c0[];
extern unsigned char DAT_00551409;
extern unsigned char DAT_0055140a;

void classTITLE_TASK::task_init()
{
    int i;

    mMode = 1;
    mStep = 0;
    m2 = 0;
    m3 = 0;
    DAT_004ea168 = 0;
    DAT_004ea16c = 0;
    for (i = 0; i < 5; i++) {
        DAT_004ea184[i] = 0;
        DAT_004ea170[i] = 0;
    }
    DAT_004ea14b = 0;
    if (DAT_004bd720.status(2)) {
        DAT_004bd720.kill(2);
    }
    for (i = 0; i < 5; i++) {
        DAT_004ea184[i] = 0;
        DAT_004ea170[i] = 0;
    }
    DAT_004ea184[0] = DAT_004ea184[1] | DAT_004ea184[2] | DAT_004ea184[3] | DAT_004ea184[4];
    DAT_004bf9c0.init(1);
    DAT_004ea16c = 0;
    DAT_004ecd44 = 0xf85000;
    DAT_004bd6c0.init((void *)0x1c12000, 0x3c9800);
    DAT_004bd6f0.init((void *)0xa90000, 0xa0000);
    DAT_004e69e0.init();
    DAT_004e69e0.work_clear();
    DAT_004ecd50.frame_free(3);
    DAT_004ecd50.frame_init(3);
    DAT_004bf9c0.player_resource_free();
    DAT_004e7490.game_init();
    DAT_004c45b9 = 0;
    DAT_004c45c0 = 0;
    DAT_004c67e0 = 0;
    Dma_ot_init(DAT_004c47b0, 0x101);
    Dma_ot_init(DAT_004c57c0, 0x101);
    Dma_ot_init(DAT_004c69d0, 0x101);
    Dma_ot_init(DAT_004c79e0, 0x101);
    DAT_004f57d0.seq_init();
    DAT_00547280.init();
    DAT_0055f7d0.init();
    DAT_00503b80.area_init();
    DAT_00547280.init();
    DAT_00568960.init();
    DAT_00564980.init();
    DAT_00568840.reset();
    if (!(DAT_004be2d8 & 2)) {
        game_sys_init(0);
    }
    DAT_004f0830.init(1, 3);
    DAT_00550140.init();
    DAT_00504cc0.init(2);
    DAT_00504cc0.init(3);
    DAT_00504cc0_drv.set_mastervol(DAT_004668c0[DAT_0055140a], -1, -1);
    DAT_00555680.set_bgm_volume(DAT_00551409 * 90 / 10);
    m14 = 0;
    mpSpr0 = (classANM_SPR *)DAT_004bd6c0.malloc(0xfac, 16);
    if (mpSpr0) {
        mpSpr0->init();
    }
    m18 = 0;
    mpSpr1 = (classANM_SPR *)DAT_004bd6c0.malloc(0xfac, 16);
    if (mpSpr1) {
        mpSpr1->init();
    }
    DAT_004bf9c0.title_data_load();
    DAT_00503b40.fade_in(60, 0, 0, 0xff, 0xfffffd);
}

#endif
