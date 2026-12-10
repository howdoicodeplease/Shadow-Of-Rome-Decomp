// Recovered from c_model_base.cpp: light_init at 0x2220c0, 368 bytes.

// light_init at 0x2220c0, 368 bytes.

#ifndef RECOVERED_LIGHT_INIT_CPP
#define RECOVERED_LIGHT_INIT_CPP

#include "include/vu0.h"

class classMODEL_BASE {
public:
    unsigned int m00;      // +0x00
    unsigned char _pad_4[0x15c - 4];
    unsigned int m15c;     // +0x15c
    unsigned int m160;     // +0x160

    void light_init();
};

extern float DAT_004d3a30[16] __attribute__((section(".data")));
extern float DAT_004d39f0[16] __attribute__((section(".data")));

void classMODEL_BASE::light_init()
{
    if (!(m00 & 4)) {
        sceVu0CopyMatrix((float (*)[4])m160,
                         (const float (*)[4])DAT_004d3a30);
        sceVu0CopyMatrix((float (*)[4])m15c,
                         (const float (*)[4])DAT_004d39f0);
    } else {
        sceVu0CopyMatrix((float (*)[4])m160,
                         (const float (*)[4])DAT_004d3a30);

        ((float *)m15c)[0] = 0.0f;
        ((float *)m15c)[1] = 0.0f;
        ((float *)m15c)[2] = 0.0f;
        ((float *)m15c)[3] = 0.0f;
        ((float *)m15c)[4] = 0.0f;
        ((float *)m15c)[5] = 0.0f;
        ((float *)m15c)[6] = 0.0f;
        ((float *)m15c)[7] = 0.0f;
        ((float *)m15c)[8] = 0.0f;
        ((float *)m15c)[9] = 0.0f;
        ((float *)m15c)[10] = 0.0f;
        ((float *)m15c)[11] = 0.0f;
        ((float *)m15c)[12] = 1.0f;
        ((float *)m15c)[13] = 1.0f;
        ((float *)m15c)[14] = 1.0f;
        ((float *)m15c)[15] = 0.0f;
    }
}

#endif
