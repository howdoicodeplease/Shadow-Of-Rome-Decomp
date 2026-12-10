// Recovered from c_water.cpp: param_update at 0x306570, 248 bytes.
// group1 clean C

#ifndef RECOVERED_PARAM_UPDATE_CPP
#define RECOVERED_PARAM_UPDATE_CPP

// Recovered from c_water.cpp: classWATER_SURFACE::param_update at 0x306570, 248 bytes.
// Clamps the layer count to 1..4 and, if the grid size or the number of
// textures changed, resizes the arrays and rebuilds the draw tags.

class classWATER_SURFACE {
public:
    unsigned char _pad_0[3];
    signed char mLayer;             // +0x003
    unsigned char _pad_4[0x28 - 0x4];
    unsigned short mDiv_x;          // +0x028
    unsigned short mDiv_z;          // +0x02a
    unsigned char _pad_2c[0x234 - 0x2c];
    unsigned int mOld_div_x;        // +0x234
    unsigned int mOld_div_z;        // +0x238
    unsigned char _pad_23c[0x288 - 0x23c];
    void *mpTex[4];                 // +0x288
    int array_resize();
    void make_draw_tag();
    void param_update();
};

void classWATER_SURFACE::param_update()
{
    int change = 0;
    unsigned int n;

    mDiv_x &= 0x7fc;
    mLayer = ((mLayer > 1 ? mLayer : 1) > 4) ? 4 : (mLayer > 1 ? mLayer : 1);
    if (mOld_div_x != mDiv_x) {
        change = 1;
    }
    if (mOld_div_z != mDiv_z) {
        change = 1;
    }
    for (n = 0; n < 4; n++) {
        if (mpTex[n] == 0) {
            break;
        }
    }
    if (n != mLayer) {
        change = 1;
    }
    if (change && array_resize()) {
        make_draw_tag();
    }
}

#endif
