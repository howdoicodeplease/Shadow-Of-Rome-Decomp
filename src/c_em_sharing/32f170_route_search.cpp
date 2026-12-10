// Recovered from c_em_sharing.cpp: route_search at 0x32f170, 168 bytes.
// switch cases 0, 1, 2 in source order give retail's 2, 1, 0 compares

#ifndef RECOVERED_ROUTE_SEARCH_CPP
#define RECOVERED_ROUTE_SEARCH_CPP

#include "include/vu0.h"

extern unsigned short DAT_004be2e8;

class classEM_SHARING {
public:
    unsigned char m0;
    unsigned char _pad_1;
    signed char m2;
    signed char m3;
    unsigned char _pad_4[0x10 - 4];
    sceVu0FVECTOR m10;
    sceVu0FVECTOR m20;
    sceVu0FVECTOR m30;
    int m40;
    int m44;
    int route_search(float* pos_next, int area_now, float* pos_now, int area_dst, float* pos_dst);
};

int classEM_SHARING::route_search(float* pos_next, int area_now, float* pos_now, int area_dst,
                                  float* pos_dst)
{
    sceVu0CopyVector(pos_next, m30);
    if (area_now == -1) {
        area_now = DAT_004be2e8;
    }
    m40 = area_now;
    sceVu0CopyVector(m10, pos_now);
    if (area_dst == -1) {
        area_dst = DAT_004be2e8;
    }
    m44 = area_dst;
    sceVu0CopyVector(m20, pos_dst);
    m0 = 1;
    switch (m2) {
    case 0:
        return -3;
    case 1:
    case 2:
        return m3;
    }
    return -4;
}

#endif
