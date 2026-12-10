// Recovered from c_sndsys.cpp: search_SE at 0x22a470, 156 bytes.
// small thread clean C: flat se[] index (core&1)*24+i, byte masks before shifts

#ifndef RECOVERED_SEARCH_SE_CPP
#define RECOVERED_SEARCH_SE_CPP

struct SE_WORK {
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    unsigned char m3;
    char pad[0x3c];
};

class classSNDSYS {
public:
    char pad[0x23a0];
    SE_WORK se[48];
};

extern classSNDSYS DAT_00504cc0;

unsigned int search_SE(unsigned char core_no, unsigned int se_def)
{
    unsigned char i;
    unsigned int ret_bit = 0;

    for (i = 0; i < 24; i++) {
        if (DAT_00504cc0.se[(core_no & 1) * 24 + i].m1 == (se_def & 0xff00) >> 8 &&
            DAT_00504cc0.se[(core_no & 1) * 24 + i].m2 == (se_def & 0xff0000) >> 16 &&
            DAT_00504cc0.se[(core_no & 1) * 24 + i].m3 == (se_def & 0xff000000) >> 24) {
            ret_bit |= 1 << i;
        }
    }
    return ret_bit;
}

#endif
