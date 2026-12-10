// Recovered from c_shadow.cpp: packet_set_light at 0x3bf1c0, 264 bytes.
// light matrices into the VU1 packet

// Recovered from c_shadow.cpp: classSHADOW::packet_set_light at 0x3bf1c0, 264 bytes.
// classSHADOW::packet_set_light: adds the light colour matrix (pLc_mat) and
// the light vector matrix (pLv_mat) to the VU1 packet at p, each behind its
// own DMA cnt tag and VIF unpack, and returns the packet end. A null matrix
// is skipped.

#ifndef RECOVERED_PACKET_SET_LIGHT_CPP
#define RECOVERED_PACKET_SET_LIGHT_CPP

#include "include/vu0.h"

class QWORD {
public:
    unsigned long I64[2];
};

extern QWORD *DAT_004b1f5c __attribute__((section(".sdata")));

class classSHADOW {
public:
    QWORD *packet_set_light(QWORD *p, sceVu0FMATRIX *pLc_mat, sceVu0FMATRIX *pLv_mat);
};

QWORD *classSHADOW::packet_set_light(QWORD *p, sceVu0FMATRIX *pLc_mat, sceVu0FMATRIX *pLv_mat)
{
    if (pLc_mat != 0) {
        ((unsigned int *)p)[0] = 0x10000000;
        ((unsigned int *)p)[1] = 0;
        ((unsigned int *)p)[2] = 0x01000404;
        ((unsigned int *)p)[3] = 0x6c0403f8;
        DAT_004b1f5c = p;
        p++;
        sceVu0CopyMatrix((float (*)[4])p, *pLc_mat);
        p += 4;
        *(short *)DAT_004b1f5c = (p - DAT_004b1f5c) - 1;
    }
    if (pLv_mat != 0) {
        ((unsigned int *)p)[0] = 0x10000000;
        ((unsigned int *)p)[1] = 0;
        ((unsigned int *)p)[2] = 0x01000404;
        ((unsigned int *)p)[3] = 0x6c0403fc;
        DAT_004b1f5c = p;
        p++;
        sceVu0CopyMatrix((float (*)[4])p, *pLv_mat);
        p += 4;
        *(short *)DAT_004b1f5c = (p - DAT_004b1f5c) - 1;
    }
    return p;
}

#endif
