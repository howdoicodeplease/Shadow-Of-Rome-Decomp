// Recovered from c_em_sharing.cpp: route_search_start at 0x32f290, 156 bytes.
// the two area defaults need separate locals

#ifndef RECOVERED_ROUTE_SEARCH_START_CPP
#define RECOVERED_ROUTE_SEARCH_START_CPP

#include "include/vu0.h"

extern unsigned short DAT_004be2e8;

class classEM_SHARING {
public:
    unsigned char m0;
    unsigned char _pad_1;
    unsigned char m2;
    signed char m3;
    unsigned char _pad_4[0x10 - 4];
    sceVu0FVECTOR m10;
    sceVu0FVECTOR m20;
    sceVu0FVECTOR m30;
    int m40;
    int m44;
    unsigned char _pad_48[0x4b - 0x48];
    unsigned char m4B;
    int route_search_start(int area_now, float* pos_now, int area_dst, float* pos_dst);
};

int classEM_SHARING::route_search_start(int area_now, float* pos_now, int area_dst, float* pos_dst)
{
    int now = area_now;
    int dst;
    if (now == -1) {
        now = DAT_004be2e8;
    }
    m40 = now;
    sceVu0CopyVector(m10, pos_now);
    dst = area_dst;
    if (dst == -1) {
        dst = DAT_004be2e8;
    }
    m44 = dst;
    sceVu0CopyVector(m20, pos_dst);
    m0 = 1;
    if (area_now == area_dst) {
        m4B = 2;
    }
    else {
        m4B = 1;
    }
    m2 = 2;
    m3 = 1;
    sceVu0CopyVector(m30, pos_dst);
    return m3;
}

#endif
