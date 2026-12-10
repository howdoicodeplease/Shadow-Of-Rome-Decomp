// Recovered from c_salvo_list.cpp: init at 0x3edbf0, 404 bytes.
// classSALVO_LIST::init: if (!mode) avoids the andi re-mask of the u8 param

#ifndef RECOVERED_INIT_CPP
#define RECOVERED_INIT_CPP

class classTEX_HANDLE;

class classFADE_TASK {
public:
    void fade_in(unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
};

class classVRAM {
public:
    void frame_free(unsigned char);
    void frame_init(unsigned char);
    classTEX_HANDLE *get_tex_handle(unsigned char, unsigned int);
};

class classRESOURCE {
public:
    void subscreen_data_load(unsigned char *, unsigned char, unsigned char);
};

class classANM_SPR {
public:
    void tex_data_set(classTEX_HANDLE *);
};

class classSALVO_LIST {
public:
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mSub_rno0;
    unsigned char mSub_rno1;
    int mFree0;
    int mFree1;
    int mFree2;
    int mFree3;
    int mFree4;
    unsigned char m18;
    unsigned char m19;
    unsigned char mMode;
    unsigned char mComplete_flg;
    int init(unsigned char mode);
    unsigned char complete_check(unsigned char);
};

extern classFADE_TASK DAT_00503b40;
extern classVRAM DAT_004ecd50;
extern classRESOURCE DAT_004bf9c0;
extern classANM_SPR DAT_00550148;
extern unsigned int DAT_004ea168;
extern unsigned char *DAT_005510f4;

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg, signed char Par0, unsigned char Par1);

int classSALVO_LIST::init(unsigned char mode)
{
    int ret;
    classTEX_HANDLE *pTex_handle;

    mRno0 = 0;
    ret = 1;
    mRno1 = 2;
    mSub_rno0 = 0;
    mSub_rno1 = 0;
    mFree0 = 0;
    mFree1 = 0;
    mFree2 = 0;
    mFree3 = 0;
    mFree4 = 0;
    m18 = 0;
    m19 = 0;
    mMode = mode;
    if (!mode) {
        DAT_00503b40.fade_in(10, 0, 0, 255, 0xfffffd);
    } else {
        DAT_004ea168 &= ~0x10000;
        DAT_004ecd50.frame_free(8);
        DAT_004ecd50.frame_init(8);
        DAT_004bf9c0.subscreen_data_load(DAT_005510f4, 2, 0);
        pTex_handle = DAT_004ecd50.get_tex_handle(8, 547);
        if (pTex_handle)
            DAT_00550148.tex_data_set(pTex_handle);
        else
            ret = 0;
        DAT_00503b40.fade_in(15, 0, 0, 255, 0xfffffd);
    }
    mComplete_flg = complete_check(mode);
    if (ret)
        se_call(0x7000400, (unsigned int)this, 0, 0, 0, 0);
    return ret;
}

#endif
