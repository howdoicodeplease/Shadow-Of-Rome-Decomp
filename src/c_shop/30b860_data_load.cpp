#ifndef RECOVERED_C_SHOP_DATA_LOAD_CPP
#define RECOVERED_C_SHOP_DATA_LOAD_CPP

// Recovered from c_shop.cpp: classSHOP::data_load at 0x30b860, 152 bytes.
// Clears bit 15 of the global word at 0x4ea168, frees and re-inits VRAM frame
// 9, loads subscreen resource 3 into mpShop_data, fetches texture handle
// (frame 8, kind 803) and hands it to the ANM_SPR.
//
// The real linkage is data_load__9classSHOPFi: the int parameter is present
// but unused (DWARF omits it).

class classTEX_HANDLE;
class classANM_SPR;

class classVRAM {
public:
    void frame_free(unsigned char Frame);
    void frame_init(unsigned char Frame);
    classTEX_HANDLE *get_tex_handle(unsigned char Frame, unsigned int Kind);
};

class classRESOURCE {
public:
    int subscreen_data_load(unsigned char *pAdr, unsigned char id,
                            unsigned char type);
};

class classANM_SPR {
public:
    int tex_data_set(classTEX_HANDLE *phTex);
};

extern classVRAM Vram;
extern classRESOURCE Resource;
extern unsigned int DAT_004ea168;

class classSHOP {
public:
    classANM_SPR *mpAnm_spr;
    char pad0[0x44 - 4];
    unsigned char *mpShop_data;
    classTEX_HANDLE *mpShop_tex_handle;

    void data_load(int);
};

void classSHOP::data_load(int)
{
    DAT_004ea168 &= 0xffff7fff;
    Vram.frame_free(9);
    Vram.frame_init(9);
    Resource.subscreen_data_load(mpShop_data, 3, 0);
    mpShop_tex_handle = Vram.get_tex_handle(8, 803);
    mpAnm_spr->tex_data_set(mpShop_tex_handle);
}

#endif
