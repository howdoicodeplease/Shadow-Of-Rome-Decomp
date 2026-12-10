// Recovered from c_pause_menu.cpp: classPAUSE_MENU::data_load
// at 0x34aa50, 180 bytes.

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
    void subscreen_data_load(unsigned char *, unsigned char, unsigned char);
};
class classANM_SPR {
public:
    void tex_data_set(classTEX_HANDLE *);
};
class classPAUSE_MENU {
public:
    int data_load(int arg);
};

extern "C" unsigned int DAT_004ea168;
extern "C" classVRAM DAT_004ecd50;
extern "C" classRESOURCE DAT_004bf9c0;
extern "C" classANM_SPR DAT_00550148;
extern "C" void *DAT_005510f4;

int classPAUSE_MENU::data_load(int arg)
{
    int ret = 1;
    DAT_004ea168 &= 0xfffeffff;
    DAT_004ecd50.frame_free(8);
    DAT_004ecd50.frame_init(8);
    DAT_004bf9c0.subscreen_data_load((unsigned char *)DAT_005510f4, 2, 0);
    classTEX_HANDLE *handle = DAT_004ecd50.get_tex_handle(8, 547);
    if (handle != 0)
        DAT_00550148.tex_data_set(handle);
    else
        ret = 0;
    return ret;
}

#endif
