// Recovered from c_snddrv.cpp: search_free_vch at 0x227050, 264 bytes.
// group1 clean C

#ifndef RECOVERED_SEARCH_FREE_VCH_CPP
#define RECOVERED_SEARCH_FREE_VCH_CPP

// Recovered from c_snddrv.cpp: classSNDDRV::search_free_vch at 0x227050, 264 bytes.
// Finds a free voice channel on core 0 (channels 0..23) and/or core 1
// (24..47): enabled in the core's mask and not in use; clears it and
// returns its number, or -1.

struct SND_VCH {
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    unsigned char m3;
    int m4;
    unsigned char _pad_8[0xf - 0x8];
    unsigned char mUse;            // +0x0f
    unsigned char _pad_10[0x40 - 0x10];
};

class classSNDDRV {
public:
    unsigned char _pad_0[0x23a0];
    SND_VCH mVch[48];              // +0x23a0
    unsigned char _pad_2fa0[0x3188 - 0x2fa0];
    unsigned int mCore_mask[2];    // +0x3188
    int search_free_vch(unsigned int core_mode);
};

int classSNDDRV::search_free_vch(unsigned int core_mode)
{
    unsigned int i;
    unsigned int bit;

    if (core_mode == 0 || (core_mode & 2)) {
        for (i = 0, bit = 0; i < 24; i++, bit++) {
            if ((mCore_mask[0] & (1 << bit)) && mVch[i].mUse == 0) {
                mVch[i].m4 = 0;
                mVch[i].m0 = 0;
                mVch[i].m1 = 0;
                mVch[i].m2 = 0;
                mVch[i].m3 = 0;
                return i;
            }
        }
    }
    if (core_mode == 1 || (core_mode & 2)) {
        for (i = 24, bit = 0; i < 48; i++, bit++) {
            if ((mCore_mask[1] & (1 << bit)) && mVch[i].mUse == 0) {
                mVch[i].m4 = 0;
                mVch[i].m0 = 0;
                mVch[i].m1 = 0;
                mVch[i].m2 = 0;
                mVch[i].m3 = 0;
                return i;
            }
        }
    }
    return -1;
}

#endif
