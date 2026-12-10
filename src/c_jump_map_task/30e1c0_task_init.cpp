// Recovered from c_jump_map_task.cpp: task_init at 0x30e1c0, 484 bytes.
// exact; classJUMP_MAP_TASK::task_init, lang_get inline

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

class classJUMP_MAP_TASK {
public:
    unsigned char mRno0;
    unsigned char mRno1;
    char pad2[6];
    classANM_SPR *mpSpr0;
    classANM_SPR *mpSpr1;
    char pad10[0x1a - 0x10];
    short m1a;
    char pad1c[0x24 - 0x1c];
    int m24[16];
    void task_init();
};

extern classSCREFC DAT_00547280;
extern classMESSAGE DAT_004f0830;
extern classRESOURCE DAT_004bf9c0;
extern classVRAM DAT_004ecd50;
extern classSNDSYS DAT_00504cc0;
extern classHEAP DAT_004bd6c0;
extern classWORK_MAN DAT_004e69e0;
extern classSHADOW DAT_00564980;
extern classEFFANIM DAT_00568840;
extern int DAT_004ea16c;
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

void classJUMP_MAP_TASK::task_init()
{
    int ii;

    mRno0 = 1;
    mRno1 = 0;
    m1a = 0;
    for (ii = 0; ii < 16; ii++)
        m24[ii] = -1;
    DAT_004bf9c0.init(1);
    DAT_004bd6c0.init((void *)0x1c12000, 0x3c9800);
    DAT_004e69e0.init();
    DAT_004ea16c = 0;
    mpSpr0 = (classANM_SPR *)DAT_004bd6c0.malloc(0xfac, 16);
    mpSpr1 = (classANM_SPR *)DAT_004bd6c0.malloc(0xfac, 16);
    mpSpr0->init();
    mpSpr1->init();
    DAT_004ecd50.frame_free(3);
    DAT_004ecd50.frame_init(3);
    DAT_004f0830.init(1, 3);
    DAT_00547280.init();
    DAT_00564980.init();
    DAT_00568840.reset();
    DAT_00504cc0.init(4);
    DAT_004bf9c0.demo_data_load(14, lang_get());
    mpSpr0->tex_data_set(DAT_004ecd50.get_tex_handle(3, 0x523));
    mpSpr1->tex_data_set(DAT_004ecd50.get_tex_handle(3, 0x1223));
}

#endif
