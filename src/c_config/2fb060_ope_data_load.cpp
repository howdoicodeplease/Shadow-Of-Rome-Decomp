// Recovered from c_config.cpp: ope_data_load at 0x2fb060, 268 bytes.
// Fable clean C

#ifndef RECOVERED_OPE_DATA_LOAD_CPP
#define RECOVERED_OPE_DATA_LOAD_CPP

class classTEX_HANDLE;

class classVRAM {
public:
    void frame_free(unsigned char);
    void frame_init(unsigned char);
    classTEX_HANDLE *get_tex_handle(unsigned char, unsigned int);
};

class classRESOURCE {
public:
    void demo_data_load(unsigned char, unsigned char);
};

class classANM_SPR {
public:
    void tex_data_set(classTEX_HANDLE *);
};

class classCONFIG {
public:
    classANM_SPR *mpSpr;
    char pad4[0x14 - 4];
    unsigned int m14;
    int ope_data_load(int type);
};

extern classVRAM DAT_004ecd50;
extern classRESOURCE DAT_004bf9c0;
extern unsigned char DAT_0055140f;
extern unsigned char DAT_00551404;
extern unsigned int DAT_004ea168;

static inline int get_lang()
{
    int ret = 0;
    if (!DAT_0055140f)
        ret = DAT_00551404;
    return ret;
}

int classCONFIG::ope_data_load(int type)
{
    classTEX_HANDLE *pSubtask_tex_handle;
    unsigned char data_id;
    unsigned char lang_id;

    if (type >= 0) {
        lang_id = DAT_0055140f == 0 ? DAT_00551404 : 0;
        DAT_004ea168 &= ~0x8000;
        DAT_004ecd50.frame_free(9);
        DAT_004ecd50.frame_init(9);
        m14 = 0xb30000;
        if (type == 1)
            data_id = lang_id + 9;
        else if (type == 2)
            data_id = lang_id + 18;
        else
            data_id = lang_id;
        DAT_004bf9c0.demo_data_load(8, data_id);
        pSubtask_tex_handle = DAT_004ecd50.get_tex_handle(9, 0xc23);
        if (pSubtask_tex_handle)
            mpSpr->tex_data_set(pSubtask_tex_handle);
    }
    return 1;
}

#endif
