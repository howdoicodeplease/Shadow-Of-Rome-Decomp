// Recovered from c_system.cpp: Pad_custom at 0x1e8160, 852 bytes.
// group3 clean C

#ifndef RECOVERED_PAD_CUSTOM_CPP
#define RECOVERED_PAD_CUSTOM_CPP

class classPAD {
public:
    void custom_init(int no);
    void custom_add(int no, unsigned int src, unsigned int dst);
};

extern classPAD Pad;
extern unsigned char DAT_00551401;

int Pad_custom(int no, unsigned int type)
{
    Pad.custom_init(no);
    Pad.custom_add(no, 1, DAT_00551401 == 1 ? 0x2000 : 0x6000);
    Pad.custom_add(no, 2, DAT_00551401 == 1 ? 0x4000 : 0x1000);
    Pad.custom_add(no, 4, 0x40020);
    Pad.custom_add(no, 8, 0x100080);
    Pad.custom_add(no, 0x10, 0x80040);
    Pad.custom_add(no, 0x20, 0x20010);
    Pad.custom_add(no, 0x40, 8);
    Pad.custom_add(no, 0x1000, 0x200000);
    Pad.custom_add(no, 0x2000, 0x800000);
    Pad.custom_add(no, 0x4000, 0x1000000);
    Pad.custom_add(no, 0x8000, 0x400000);
    Pad.custom_add(no, 0x100, 0x20000);
    Pad.custom_add(no, 0x200, 0x80000);
    Pad.custom_add(no, 0x400, 0x100000);
    Pad.custom_add(no, 0x800, 0x40000);
    Pad.custom_add(no, 0x10000, 0x800);
    Pad.custom_add(no, 0x20000, 0x4000);
    Pad.custom_add(no, 0x40000, 0x8000);
    Pad.custom_add(no, 0x80000, 0x1000);
    Pad.custom_add(no, 0x100000, 0x200);
    Pad.custom_add(no, 0x200000, 0x2000);
    Pad.custom_add(no, 0x400000, 0x400);
    Pad.custom_add(no, 0x800000, 0x100);
    Pad.custom_add(no, 0x1000000, 0x400);
    Pad.custom_add(no, 0x2000000, 0x20);
    Pad.custom_add(no, 0x4000000, 0x80);
    Pad.custom_add(no, 0x8000000, 0x10);
    Pad.custom_add(no, 0x10000000, 0x10);
    Pad.custom_add(no, 0x20000000, 0x40);
    Pad.custom_add(no, 0x80, 4);
    Pad.custom_add(no, 0x40000000, 1);
    return 0;
}

#endif
