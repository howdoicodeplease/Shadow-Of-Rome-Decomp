// Recovered from c_sndsys.cpp: secall_clear at 0x229d50, 1816 bytes.
// secall_clear: key off sound-effect voice groups on both cores

// secall_clear at 0x229d50, 1816 bytes.
// Keys off groups of sound-effect voices on both SPU cores. Types 0 and 1
// stop everything except the listed sounds; types 2 to 5 stop only the
// listed groups.

#ifndef RECOVERED_SECALL_CLEAR_CPP
#define RECOVERED_SECALL_CLEAR_CPP

class classSNDSYS;

extern "C" {
unsigned int search_SE(unsigned char, unsigned int);
void set_vch_keyoff(classSNDSYS *, unsigned int, unsigned int);
}

extern classSNDSYS DAT_00504cc0;

void secall_clear(unsigned char type)
{
    unsigned int core0_bit;
    unsigned int core1_bit;
    unsigned int tmp;

    switch (type) {
    case 0:
        core0_bit = 0xffffff;
        core1_bit = 0xffffff;
        tmp = search_SE(0, 0x4000400);
        core0_bit &= ~tmp;
        tmp = search_SE(1, 0x4000400);
        core1_bit &= ~tmp;
        break;
    case 1:
        core0_bit = 0xffffff;
        core1_bit = 0xffffff;
        tmp = search_SE(0, 0x4000400);
        core0_bit &= ~tmp;
        tmp = search_SE(1, 0x4000400);
        core1_bit &= ~tmp;
        tmp = search_SE(0, 0x3170c00);
        core0_bit &= ~tmp;
        tmp = search_SE(1, 0x3170c00);
        core1_bit &= ~tmp;
        tmp = search_SE(0, 0x150c00);
        core0_bit &= ~tmp;
        tmp = search_SE(1, 0x150c00);
        core1_bit &= ~tmp;
        break;
    case 2:
        core0_bit = 0;
        core1_bit = 0;
        tmp = search_SE(0, 0x8490b00);
        core0_bit |= tmp;
        tmp = search_SE(1, 0x8490b00);
        core1_bit |= tmp;
        tmp = search_SE(0, 0xb490b00);
        core0_bit |= tmp;
        tmp = search_SE(1, 0xb490b00);
        core1_bit |= tmp;
        tmp = search_SE(0, 0xe490b00);
        core0_bit |= tmp;
        tmp = search_SE(1, 0xe490b00);
        core1_bit |= tmp;
        tmp = search_SE(0, 0x11490b00);
        core0_bit |= tmp;
        tmp = search_SE(1, 0x11490b00);
        core1_bit |= tmp;
        break;
    case 3:
        core0_bit = 0;
        core1_bit = 0;
        tmp = search_SE(0, 0x10020c00);
        core0_bit |= tmp;
        tmp = search_SE(1, 0x10020c00);
        core1_bit |= tmp;
        tmp = search_SE(0, 0x11020c00);
        core0_bit |= tmp;
        tmp = search_SE(1, 0x11020c00);
        core1_bit |= tmp;
        tmp = search_SE(0, 0x12020c00);
        core0_bit |= tmp;
        tmp = search_SE(1, 0x12020c00);
        core1_bit |= tmp;
        tmp = search_SE(0, 0x13020c00);
        core0_bit |= tmp;
        tmp = search_SE(1, 0x13020c00);
        core1_bit |= tmp;
        tmp = search_SE(0, 0x14020c00);
        core0_bit |= tmp;
        tmp = search_SE(1, 0x14020c00);
        core1_bit |= tmp;
        tmp = search_SE(0, 0x15020c00);
        core0_bit |= tmp;
        tmp = search_SE(1, 0x15020c00);
        core1_bit |= tmp;
        tmp = search_SE(0, 0x16020c00);
        core0_bit |= tmp;
        tmp = search_SE(1, 0x16020c00);
        core1_bit |= tmp;
        tmp = search_SE(0, 0x17020c00);
        core0_bit |= tmp;
        tmp = search_SE(1, 0x17020c00);
        core1_bit |= tmp;
        break;
    case 4:
        core0_bit = 0;
        core1_bit = 0;
        tmp = search_SE(0, 0x20c00);
        core0_bit |= tmp;
        tmp = search_SE(1, 0x20c00);
        core1_bit |= tmp;
        tmp = search_SE(0, 0x1020c00);
        core0_bit |= tmp;
        tmp = search_SE(1, 0x1020c00);
        core1_bit |= tmp;
        tmp = search_SE(0, 0x2020c00);
        core0_bit |= tmp;
        tmp = search_SE(1, 0x2020c00);
        core1_bit |= tmp;
        tmp = search_SE(0, 0x3020c00);
        core0_bit |= tmp;
        tmp = search_SE(1, 0x3020c00);
        core1_bit |= tmp;
        tmp = search_SE(0, 0x4020c00);
        core0_bit |= tmp;
        tmp = search_SE(1, 0x4020c00);
        core1_bit |= tmp;
        tmp = search_SE(0, 0x5020c00);
        core0_bit |= tmp;
        tmp = search_SE(1, 0x5020c00);
        core1_bit |= tmp;
        tmp = search_SE(0, 0x6020c00);
        core0_bit |= tmp;
        tmp = search_SE(1, 0x6020c00);
        core1_bit |= tmp;
        tmp = search_SE(0, 0x7020c00);
        core0_bit |= tmp;
        tmp = search_SE(1, 0x7020c00);
        core1_bit |= tmp;
        tmp = search_SE(0, 0x10020c00);
        core0_bit |= tmp;
        tmp = search_SE(1, 0x10020c00);
        core1_bit |= tmp;
        tmp = search_SE(0, 0x11020c00);
        core0_bit |= tmp;
        tmp = search_SE(1, 0x11020c00);
        core1_bit |= tmp;
        tmp = search_SE(0, 0x12020c00);
        core0_bit |= tmp;
        tmp = search_SE(1, 0x12020c00);
        core1_bit |= tmp;
        tmp = search_SE(0, 0x13020c00);
        core0_bit |= tmp;
        tmp = search_SE(1, 0x13020c00);
        core1_bit |= tmp;
        tmp = search_SE(0, 0x14020c00);
        core0_bit |= tmp;
        tmp = search_SE(1, 0x14020c00);
        core1_bit |= tmp;
        tmp = search_SE(0, 0x15020c00);
        core0_bit |= tmp;
        tmp = search_SE(1, 0x15020c00);
        core1_bit |= tmp;
        tmp = search_SE(0, 0x16020c00);
        core0_bit |= tmp;
        tmp = search_SE(1, 0x16020c00);
        core1_bit |= tmp;
        tmp = search_SE(0, 0x17020c00);
        core0_bit |= tmp;
        tmp = search_SE(1, 0x17020c00);
        core1_bit |= tmp;
        break;
    case 5:
        core0_bit = 0;
        core1_bit = 0;
        tmp = search_SE(0, 0x20c00);
        core0_bit |= tmp;
        tmp = search_SE(1, 0x20c00);
        core1_bit |= tmp;
        tmp = search_SE(0, 0x1020c00);
        core0_bit |= tmp;
        tmp = search_SE(1, 0x1020c00);
        core1_bit |= tmp;
        tmp = search_SE(0, 0x2020c00);
        core0_bit |= tmp;
        tmp = search_SE(1, 0x2020c00);
        core1_bit |= tmp;
        tmp = search_SE(0, 0x3020c00);
        core0_bit |= tmp;
        tmp = search_SE(1, 0x3020c00);
        core1_bit |= tmp;
        tmp = search_SE(0, 0x4020c00);
        core0_bit |= tmp;
        tmp = search_SE(1, 0x4020c00);
        core1_bit |= tmp;
        tmp = search_SE(0, 0x5020c00);
        core0_bit |= tmp;
        tmp = search_SE(1, 0x5020c00);
        core1_bit |= tmp;
        tmp = search_SE(0, 0x6020c00);
        core0_bit |= tmp;
        tmp = search_SE(1, 0x6020c00);
        core1_bit |= tmp;
        tmp = search_SE(0, 0x7020c00);
        core0_bit |= tmp;
        tmp = search_SE(1, 0x7020c00);
        core1_bit |= tmp;
        break;
    }
    set_vch_keyoff(&DAT_00504cc0, core0_bit, core1_bit);
}

#endif
