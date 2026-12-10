// Recovered from c_vibration.cpp: set_common_vib at 0x1d9650, 232 bytes.
// group3 clean C

#ifndef RECOVERED_SET_COMMON_VIB_CPP
#define RECOVERED_SET_COMMON_VIB_CPP

class classPAD;

struct VIB_SET_WORK {
    short mSmall_time;             // +0x0
    unsigned char mLarge_a;        // +0x2
    unsigned char mLarge_b;        // +0x3
    short mLarge_time;             // +0x4
};

class classVIBRATION {
public:
    signed char set_common_vib(unsigned char pad_no, unsigned char vib_type, signed char vib_size);
};

extern VIB_SET_WORK DAT_00437f80[];
extern char DAT_004bc400[];

extern "C" void vib_set_small(classPAD *, int, unsigned short);
extern "C" void vib_set_large(classPAD *, int, unsigned char, unsigned char, unsigned short);

signed char classVIBRATION::set_common_vib(unsigned char pad_no, unsigned char vib_type, signed char vib_size)
{
    VIB_SET_WORK *pVsw;

    if (vib_type > 6)
        return -1;
    if (vib_size > 7)
        vib_size = 7;
    if (vib_size < 0)
        return -1;
    pVsw = &DAT_00437f80[vib_type * 8 + vib_size];
    if (pVsw->mSmall_time)
        vib_set_small((classPAD *)DAT_004bc400, pad_no, pVsw->mSmall_time);
    if (pVsw->mLarge_time)
        vib_set_large((classPAD *)DAT_004bc400, pad_no, pVsw->mLarge_a, pVsw->mLarge_b, pVsw->mLarge_time);
    return vib_size;
}

#endif
