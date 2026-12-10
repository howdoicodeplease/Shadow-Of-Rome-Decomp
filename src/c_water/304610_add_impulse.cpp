// Recovered from c_water.cpp: add_impulse at 0x304610, 304 bytes.
// group3 clean C

#ifndef RECOVERED_ADD_IMPULSE_CPP
#define RECOVERED_ADD_IMPULSE_CPP

class classWATER_SURFACE {
public:
    unsigned char _pad_0[4];
    float mX_min;                  // +0x4
    float mZ_min;                  // +0x8
    float mX_max;                  // +0xc
    float mZ_max;                  // +0x10
    unsigned char _pad_14[0x234 - 0x14];
    unsigned int mWidth;           // +0x234
    unsigned int mHeight;          // +0x238
    unsigned int mSize_x;          // +0x23c
    unsigned char _pad_240[4];
    float *mpBuf[2];               // +0x244
    void add_impulse(float *pos, float power);
};

extern unsigned char DAT_004ea14a;

void classWATER_SURFACE::add_impulse(float *pos, float power)
{
    int x;
    int z;
    int page;

    page = DAT_004ea14a;

    if (!(pos[0] < mX_min || pos[2] < mZ_min || mX_max < pos[0] || mZ_max < pos[2])) {
    z = (int)((float)(mHeight - 1) * ((pos[2] - mZ_min) / (mZ_max - mZ_min))) + 1;
    z *= mSize_x;
    x = (int)((float)(mWidth - 1) * ((pos[0] - mX_min) / (mX_max - mX_min)));
    mpBuf[page ^ 1][x + 4 + z] += power;
    }
}

#endif
