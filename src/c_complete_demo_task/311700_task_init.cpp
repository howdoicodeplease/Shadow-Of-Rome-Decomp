// Recovered from c_complete_demo_task.cpp: task_init at 0x311700, 464 bytes.
// classCOMPLETE_DEMO_TASK::task_init: nested lang inlines

#ifndef RECOVERED_TASK_INIT_CPP
#define RECOVERED_TASK_INIT_CPP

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
class classFADE_TASK {
public:
    void fade_in(unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
};

class classCOMPLETE_DEMO_TASK {
public:
    unsigned char mRno0;
    char pad1[0xc - 1];
    classTEX_HANDLE *mpTex;
    classANM_SPR mSpr;
    char pad11[0xfbc - 0x11];
    unsigned int mFbc;
    int mFc0;
    unsigned int mEnd;
    void task_init();
};

extern classSCREFC DAT_00547280;
extern classMESSAGE DAT_004f0830;
extern classRESOURCE DAT_004bf9c0;
extern classVRAM DAT_004ecd50;
extern classSNDSYS DAT_00504cc0;
extern classFADE_TASK DAT_00503b40;
extern unsigned char DAT_004ea14b;
extern unsigned char DAT_004be2ff;
extern unsigned int DAT_004be314;
extern unsigned char DAT_0055140f;
extern unsigned char DAT_00551404;

void Clear_mem(unsigned int *, unsigned int *);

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

void classCOMPLETE_DEMO_TASK::task_init()
{
    DAT_00547280.init();
    Clear_mem((unsigned int *)this, &mEnd);
    DAT_004ea14b = 0;
    mRno0 = 1;
    DAT_004f0830.init(1, 3);
    mSpr.init();
    DAT_004bf9c0.init(1);
    DAT_004ecd50.frame_free(3);
    DAT_004ecd50.frame_init(3);
    DAT_004bf9c0.demo_data_load(2, DAT_004be2ff);
    mpTex = DAT_004ecd50.get_tex_handle(3, 0x4010);
    DAT_00504cc0.init(4);
    DAT_00503b40.fade_in(60, 0, 0, 255, 0xfffffd);
    mFbc = DAT_004be314;
    switch (lang_get()) {
    case 5:
        mFc0 = 12;
        break;
    case 4:
        mFc0 = 13;
        break;
    case 7:
        mFc0 = 14;
        break;
    case 6:
        mFc0 = 15;
        break;
    case 8:
        mFc0 = 16;
        break;
    default:
        mFc0 = 11;
        break;
    }
}

#endif
