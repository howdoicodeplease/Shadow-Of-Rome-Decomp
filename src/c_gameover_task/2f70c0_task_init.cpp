// Recovered from c_gameover_task.cpp: task_init at 0x2f70c0, 496 bytes.
// exact; classJUMP_MAP_TASK::task_init cousin, lang_get inline

#ifndef RECOVERED_TASK_INIT_CPP
#define RECOVERED_TASK_INIT_CPP

// classGAMEOVER_TASK::task_init (0x2f70c0): classJUMP_MAP_TASK::task_init cousin.

class classTEX_HANDLE;

class classSCREFC {
public:
    void init();
};
class classMESSAGE {
public:
    void init(unsigned char, unsigned int);
};
class classANM_SPR {
public:
    void init();
    void tex_data_set(classTEX_HANDLE *);
};
class classRESOURCE {
public:
    void init(unsigned char);
    void demo_data_load(unsigned char, unsigned char);
};
class classVRAM {
public:
    void frame_free(unsigned char);
    void frame_init(unsigned char);
    classTEX_HANDLE *get_tex_handle(unsigned char, unsigned int);
};
class classSNDSYS {
public:
    void init(unsigned int);
};
class classHEAP {
public:
    void init(void *, unsigned int);
    void *malloc(unsigned int, int);
};
class classWORK_MAN {
public:
    void init();
};
class classSHADOW {
public:
    void init();
};
class classEFFANIM {
public:
    void reset();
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

class classGAMEOVER_TASK : public classTASK_MODULE {
public:
    classANM_SPR *mpAnm_spr;
    signed char mSelect_id;
    unsigned char mCnt8;
    short mTimer16;
    unsigned int mAnm_work_no[16];
    classTEX_HANDLE *mphDemo_tex;

    void task_init();
};

extern classSCREFC DAT_00547280;
extern classMESSAGE DAT_004f0830;
extern classRESOURCE DAT_004bf9c0;
extern classVRAM DAT_004ecd50;
extern classSNDSYS DAT_00504cc0;
extern classHEAP DAT_004bd6c0;
extern classWORK_MAN DAT_004e69e0;
extern classEFFANIM DAT_00568840;
extern unsigned int DAT_004ea168;
extern unsigned int DAT_004ea16c;
extern unsigned char DAT_004ea14b;
extern unsigned char DAT_004be2f9;
extern unsigned char DAT_0055140f;
extern unsigned char DAT_00551404;

static inline int lang_sub()
{
    int l = DAT_00551404;
    if (l == 2)
        return 1;
    return l;
}

static inline unsigned char lang_get()
{
    int lang;
    if (!DAT_0055140f) {
        lang = lang_sub();
    } else {
        lang = 2;
    }
    return lang;
}

void classGAMEOVER_TASK::task_init()
{
    int i;

    mRno0 = 1;
    mCnt8 = 0;
    mTimer16 = 0;
    mSelect_id = 0;
    DAT_004ea168 &= ~0x2000;
    for (i = 0; i < 16; i++) {
        mAnm_work_no[i] = 0;
    }
    switch (DAT_004be2f9) {
    case 3:
        mRno1 = 5;
        break;
    default:
        mRno1 = 0;
        DAT_004ea14b = 1;
        DAT_004bf9c0.init(1);
        DAT_004bd6c0.init((void *)0x1c12000, 0x3c9800);
        DAT_004e69e0.init();
        DAT_004ea16c = 0;
        mpAnm_spr = (classANM_SPR *)DAT_004bd6c0.malloc(4012, 16);
        DAT_004ecd50.frame_free(3);
        DAT_004ecd50.frame_init(3);
        DAT_004f0830.init(1, 3);
        DAT_00547280.init();
        DAT_00568840.reset();
        DAT_00504cc0.init(4);
        mpAnm_spr->init();
        DAT_004bf9c0.demo_data_load(15, lang_get());
        mphDemo_tex = DAT_004ecd50.get_tex_handle(3, 0x723);
        mpAnm_spr->tex_data_set(mphDemo_tex);
        break;
    }
}

#endif
