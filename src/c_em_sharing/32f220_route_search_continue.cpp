// Recovered from c_em_sharing.cpp: route_search_continue at 0x32f220, 112 bytes.
// route_search_continue: mPos2 copy through a float* local fixes the register swap

// Recovered from c_em_sharing.cpp: route_search_continue at 0x32f220, 112 bytes.
// route_search_continue
// Byte-exact (0 words): mPos2 goes through a pointer local.

#ifndef RECOVERED_ROUTE_SEARCH_CONTINUE_CPP
#define RECOVERED_ROUTE_SEARCH_CONTINUE_CPP

#include "include/vu0.h"

class classEM_SHARING {
public:
    unsigned char m0;              // +0x00
    unsigned char _pad_1;
    unsigned char m2;              // +0x02
    signed char m3;                // +0x03
    unsigned char _pad_4[0x10 - 4];
    sceVu0FVECTOR mPos0;           // +0x10
    sceVu0FVECTOR mPos1;           // +0x20
    sceVu0FVECTOR mPos2;           // +0x30
    int m40;                       // +0x40
    int m44;                       // +0x44
    unsigned char _pad_48[0x4b - 0x48];
    unsigned char m4b;             // +0x4b
    void route_search_continue(int area_now, float * pos_now, int area_dst,
                               float * pos_dst);
};

extern unsigned short DAT_004be2e8;

void classEM_SHARING::route_search_continue(int area_now, float * pos_now,
                                            int area_dst, float * pos_dst)
{
    if (area_now == -1) {
        area_now = DAT_004be2e8;
    }
    m40 = area_now;
    sceVu0CopyVector(mPos0, pos_now);
    if (area_dst == -1) {
        area_dst = DAT_004be2e8;
    }
    m44 = area_dst;
    sceVu0CopyVector(mPos1, pos_dst);
    float *p2 = mPos2;
    m0 = 3;
    m4b = m3;
    m2 = 2;
    m3 = 1;
    sceVu0CopyVector(p2, pos_dst);
}

#endif
