// Recovered from c_savedata.cpp: config_reset at 0x2f26d0, 600 bytes.
// Fable clean C

// classCONFIGDATA::config_reset at 0x2f26d0, 600 bytes.

#ifndef RECOVERED_CONFIG_RESET_CPP
#define RECOVERED_CONFIG_RESET_CPP

#include "include/vu0.h"

typedef unsigned long u_long;

class classBGM_TASK {
public:
    void set_bgm_volume(unsigned char);
    void set_bgm_audio_mode(unsigned short mode);
};

class classSNDDRV {
public:
    void set_mastervol(int se_m_vol, int sq_m_vol, int cd_m_vol);
    void set_outputmode(unsigned int mode);
};

class classCONFIGDATA {
public:
    unsigned char m0;          // +0x0
    unsigned char m1;          // +0x1
    unsigned char m2;          // +0x2
    unsigned char m3;          // +0x3
    unsigned char m4;          // +0x4
    signed char m5;            // +0x5
    signed char m6;            // +0x6
    unsigned char m7;          // +0x7
    unsigned char m8;          // +0x8
    unsigned char m9;          // +0x9
    unsigned char ma;          // +0xa
    unsigned char mb;          // +0xb
    unsigned char mc;          // +0xc
    unsigned char md;          // +0xd
    unsigned char me;          // +0xe
    unsigned char mf;          // +0xf
    unsigned char m10;         // +0x10
    unsigned char m11;         // +0x11
    unsigned char m12;         // +0x12
    void config_reset(void);
    void config_update(void);
};

extern classBGM_TASK DAT_00555680;
extern classSNDDRV DAT_00504cc0;
extern unsigned char DAT_004668c0[];
extern unsigned char DAT_00551409;
extern unsigned int DAT_004ea168;
extern u_long DAT_004ec820;
extern u_long DAT_004ec858;

inline void classCONFIGDATA::config_update(void)
{
    int x;
    int y;

    if (mc) {
        DAT_004ea168 &= ~0x200000;
    } else {
        DAT_004ea168 |= 0x200000;
    }
    DAT_00555680.set_bgm_volume(DAT_00551409 * 90 / 10);
    DAT_00555680.set_bgm_audio_mode(m8);
    DAT_00504cc0.set_mastervol(DAT_004668c0[ma], -1, -1);
    DAT_00504cc0.set_outputmode(m8);
    y = m6;
    x = m5;
    if (m2 == 2) {
        DAT_004ec820 = DAT_004ec858 = ((u_long)(y + 72) << 12) | (u_long)(x * 5 + 636) | ((u_long)0x1fd9ff << 32) | 0x2000000;
    } else {
        DAT_004ec820 = DAT_004ec858 = ((u_long)(y + 50) << 12) | (u_long)(x * 5 + 636) | ((u_long)0x1bf9ff << 32) | 0x2000000;
    }
}


void classCONFIGDATA::config_reset(void)
{
    m6 = 0;
    m5 = 0;
    m7 = 1;
    m8 = 1;
    m9 = 10;
    ma = 10;
    mb = 10;
    mc = 1;
    md = 0;
    me = 0;
    if (m1 == 1) {
        m11 = 3;
        m10 = 1;
    } else {
        m11 = 1;
        m10 = 0;
    }
    m12 = 1;
    switch (m1) {
    case 1:
    default:
        m3 = 26;
        break;
    case 2:
        m3 = 80;
        break;
    case 3:
        m3 = 80;
        break;
    }
    config_update();
}

#endif
