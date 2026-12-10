// Recovered from c_sndsys.cpp: Loop_SE_Manager at 0x22c070, 1404 bytes.

#ifndef RECOVERED_LOOP_SE_MANAGER_CPP
#define RECOVERED_LOOP_SE_MANAGER_CPP

// Recovered from c_sndsys.cpp: Loop_SE_Manager at 0x22c070, 1404 bytes.
// clean C

// classSNDSYS::Loop_SE_Manager at 0x22c070. Collects, per sound core, the
// voices that are playing one of four looping sounds, then restarts every
// voice marked as looping (mStat 1) that is not among them.

struct VCH_MANAGER {
    float mPos[4];           // +0x00
    unsigned char mId0;      // +0x10
    unsigned char mId1;      // +0x11
    unsigned char mId2;      // +0x12
    unsigned char mId3;      // +0x13
    unsigned int mVch;       // +0x14
    unsigned int mAttr;      // +0x18
    unsigned char _pad_1c[3];
    unsigned char mStat;     // +0x1f
    unsigned char _pad_20[0x40 - 0x20];
};

class classSNDSYS {
public:
    unsigned char _pad_0[0x2390];
    VCH_MANAGER mVchm[48];   // +0x2390
    void Loop_SE_Manager(void);
};

extern classSNDSYS DAT_00504cc0;
void se_call(unsigned int id, unsigned int vch, float *pos, unsigned int vol, signed char pan, unsigned char flag);

// Bits of the 24 voices of one core (first voice `start`) whose id bytes
// 1..3 match. The voice index is stepped through a block-local copy: retail
// keeps the index as a plain counter and shifts it for every voice, which the
// compiler only does when the counter is not a simple `vch++` (that form is
// turned into a moving pointer).
static inline unsigned int vch_bit_get(int start, unsigned char id1, unsigned char id2, unsigned char id3)
{
    unsigned char i;
    unsigned int bit;
    int vch;

    bit = 0;
    for (i = 0, vch = start; i < 24; i++) {
        if (DAT_00504cc0.mVchm[vch].mId1 == id1 &&
            DAT_00504cc0.mVchm[vch].mId2 == id2 &&
            DAT_00504cc0.mVchm[vch].mId3 == id3) {
            bit |= 1 << i;
        }
        {
            int n = vch;
            n++;
            vch = n;
        }
    }
    return bit;
}

void classSNDSYS::Loop_SE_Manager(void)
{
    unsigned char i;
    unsigned int core0_bit = 0;
    unsigned int core1_bit = 0;

    core0_bit |= vch_bit_get(0, 4, 0, 4);
    core1_bit |= vch_bit_get(24, 4, 0, 4);
    core0_bit |= vch_bit_get(0, 4, 0, 6);
    core1_bit |= vch_bit_get(24, 4, 0, 6);
    core0_bit |= vch_bit_get(0, 4, 0, 8);
    core1_bit |= vch_bit_get(24, 4, 0, 8);
    core0_bit |= vch_bit_get(0, 5, 16, 1);
    core1_bit |= vch_bit_get(24, 5, 16, 1);
    for (i = 0; i < 24; i++) {
        if (mVchm[i].mStat == 1 && !(core0_bit & (1 << i))) {
            if (mVchm[i].mAttr & 1)
                se_call((mVchm[i].mId3 << 24) | (mVchm[i].mId2 << 16) | (mVchm[i].mId1 << 8) | mVchm[i].mId0, mVchm[i].mVch, 0, 4, 0, 0);
            else
                se_call((mVchm[i].mId3 << 24) | (mVchm[i].mId2 << 16) | (mVchm[i].mId1 << 8) | mVchm[i].mId0, mVchm[i].mVch, mVchm[i].mPos, 4, 0, 0);
        }
    }
    for (i = 24; i < 48; i++) {
        if (mVchm[i].mStat == 1 && !(core1_bit & (1 << (i - 24)))) {
            if (mVchm[i].mAttr & 1)
                se_call((mVchm[i].mId3 << 24) | (mVchm[i].mId2 << 16) | (mVchm[i].mId1 << 8) | mVchm[i].mId0, mVchm[i].mVch, 0, 4, 0, 0);
            else
                se_call((mVchm[i].mId3 << 24) | (mVchm[i].mId2 << 16) | (mVchm[i].mId1 << 8) | mVchm[i].mId0, mVchm[i].mVch, mVchm[i].mPos, 4, 0, 0);
        }
    }
}

#endif
