// Recovered from c_map.cpp: data_load at 0x2fda40, 208 bytes.
// classMAP::data_load matched (group2)

#ifndef RECOVERED_DATA_LOAD_CPP
#define RECOVERED_DATA_LOAD_CPP

// classMAP::data_load at 0x2fda40 (c_map.cpp).

class classVRAM;
class classTEX_HANDLE;
class classANM_SPR;

class classMAP {
public:
    classANM_SPR * mpSpr;          // +0x0
    unsigned char _pad_4[8];
    unsigned char mc;              // +0xc
    unsigned char _pad_d[0x2c - 0xd];
    int m2c;                       // +0x2c
    int data_load(int data_id);
};

extern unsigned int DAT_004ea168;
extern classVRAM DAT_004ecd50;
extern unsigned char DAT_004bf9c0[];

extern "C" void frame_free(classVRAM *, unsigned char);
extern "C" void frame_init(classVRAM *, unsigned char);
extern "C" int subscreen_data_load(unsigned char *, int, int, int);
extern "C" classTEX_HANDLE * get_tex_handle(classVRAM *, unsigned char, unsigned int);
extern "C" int tex_data_set(classANM_SPR *, classTEX_HANDLE *);

int classMAP::data_load(int data_id)
{
    int ret;
    classTEX_HANDLE * pMap_tex_handle;

    if (data_id < 0) {
        DAT_004ea168 &= ~0x10000;
        frame_free(&DAT_004ecd50, 8);
        frame_init(&DAT_004ecd50, 8);
        mc = 0;
        ret = subscreen_data_load(DAT_004bf9c0, m2c, 0, 0);
        if (ret == 1) {
            pMap_tex_handle = get_tex_handle(&DAT_004ecd50, 8, 35);
            if (pMap_tex_handle) {
                tex_data_set(mpSpr, pMap_tex_handle);
            } else {
                ret = 0;
            }
        }
    }
    return ret;
}

#endif
