// Recovered from c_water.cpp: release at 0x306810, 360 bytes.
// small thread clean C

#ifndef RECOVERED_RELEASE_CPP
#define RECOVERED_RELEASE_CPP

// classWATER_SURFACE::release  0x306810  (360 bytes)  from c_water.cpp
// Frees every buffer the water surface allocated: each free marks the
// memory control block 16 bytes before the buffer as released ('-') and
// logs the request.  Pointers are cleared afterwards.  Returns 1.

extern "C" void printf(const char *, ...);

#define WATER_FREE(p)                                              \
    if (p) {                                                       \
        unsigned char *pMcb = (unsigned char *)(p) - 16;           \
        *pMcb = '-';                                               \
        printf("[WATER] free mcb request %08X\n", pMcb);           \
    }

class classWATER_SURFACE {
public:
    unsigned char _pad_0[0x244];
    float *mpSpeed_buf[2];          // +0x244
    float *mpHeight_buf[2];         // +0x24c
    float *mpDiff_x_buf[2];         // +0x254
    float *mpDiff_z_buf[2];         // +0x25c
    void *mpVertex;                 // +0x264
    unsigned int *mpColor[4];       // +0x268
    unsigned char _pad_278[0x284 - 0x278];
    void *mpTag_buffer;             // +0x284
    void *mpPacket[4];              // +0x288
    void *mpPacket2[4];             // +0x298
    unsigned int release(void);
};

unsigned int classWATER_SURFACE::release(void)
{
    unsigned int i;

    for (i = 0; i < 2; i++) {
        WATER_FREE(mpSpeed_buf[i]);
        WATER_FREE(mpHeight_buf[i]);
        WATER_FREE(mpDiff_x_buf[i]);
        WATER_FREE(mpDiff_z_buf[i]);
        mpSpeed_buf[i] = 0;
        mpHeight_buf[i] = 0;
        mpDiff_x_buf[i] = 0;
        mpDiff_z_buf[i] = 0;
    }
    WATER_FREE(mpVertex);
    mpVertex = 0;
    WATER_FREE(mpTag_buffer);
    mpTag_buffer = 0;
    for (i = 0; i < 4; i++) {
        WATER_FREE(mpColor[i]);
        mpColor[i] = 0;
        mpPacket[i] = 0;
        mpPacket2[i] = 0;
    }
    return 1;
}

#endif
