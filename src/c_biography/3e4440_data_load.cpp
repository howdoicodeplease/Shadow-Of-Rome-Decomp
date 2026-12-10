// Recovered from c_biography.cpp: data_load at 0x3e4440, 188 bytes.
// classBIOGRAPHY::data_load from retail; volatile flag word (reloaded between the two &=)

// Recovered from c_biography.cpp: classBIOGRAPHY::data_load at 0x3e4440, 188 bytes.
// Same shape as classPAUSE_MENU::data_load (0x34aa50).

#ifndef RECOVERED_DATA_LOAD_CPP
#define RECOVERED_DATA_LOAD_CPP

class classTEX_HANDLE;
class classVRAM {
public:
    void frame_free(unsigned char);
    void frame_init(unsigned char);
    classTEX_HANDLE *get_tex_handle(unsigned char, unsigned int);
};
class classRESOURCE {
public:
    void demo_data_load(unsigned char demo_type, unsigned char demo_kind);
};
class classANM_SPR {
public:
    void tex_data_set(classTEX_HANDLE *);
};
class classBIOGRAPHY {
public:
    classANM_SPR mSpr;
    unsigned char _pad_1[4020 - 1];
    unsigned int mfb4; // +0xfb4
    int data_load(void);
};

extern "C" volatile unsigned int DAT_004ea168;
extern "C" classVRAM DAT_004ecd50;
extern "C" classRESOURCE DAT_004bf9c0;

int classBIOGRAPHY::data_load(void)
{
    classTEX_HANDLE *pTex_handle;

    DAT_004ea168 &= 0xfffeffff;
    DAT_004ea168 &= 0xffff7fff;
    DAT_004ecd50.frame_free(9);
    DAT_004ecd50.frame_init(9);
    mfb4 = 0xb30000;
    DAT_004bf9c0.demo_data_load(9, 0);
    pTex_handle = DAT_004ecd50.get_tex_handle(9, 3363);
    if (pTex_handle != 0)
        mSpr.tex_data_set(pTex_handle);
    return 1;
}

#endif
