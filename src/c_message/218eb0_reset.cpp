#ifndef RECOVERED_C_MESSAGE_RESET_CPP
#define RECOVERED_C_MESSAGE_RESET_CPP

// Recovered from c_message.cpp: classMESSAGE::reset at 0x218eb0, 172 bytes.
// Clears bit 19 of the 0x4ea16c global, zeroes the +0x4efd/+0x4efe/+0x4f12
// fields, memsets the +0x3fd8 buffer (0x80) and stores its address in
// +0x4e6c/+0x4e70, memsets +0x4c58 (8), calls default_data_init (0x2169e0),
// then resets the +0x4f04..+0x4f8c fields and returns 0.

class classMESSAGE {
public:
    char pad0[0x3fd8];
    char mBuf0[0x80];
    char pad1[0x4c58 - (0x3fd8 + 0x80)];
    char mBuf1[8];
    char pad2[0x4e6c - (0x4c58 + 8)];
    unsigned int m4e6c;
    unsigned int m4e70;
    char pad3[0x4efd - 0x4e74];
    unsigned char m4efd;
    unsigned char m4efe;
    char pad4[0x4f04 - 0x4eff];
    unsigned char m4f04;
    unsigned char m4f05;
    char pad5[0x4f0e - 0x4f06];
    short m4f0e;
    short m4f10;
    short m4f12;
    char pad6[0x4f86 - 0x4f14];
    short m4f86;
    short m4f88;
    short m4f8a;
    short m4f8c;

    int reset();
    void default_data_init();
};

extern unsigned int DAT_004ea16c;
extern "C" void ext_125d58(void *, int, unsigned int);

int classMESSAGE::reset()
{
    DAT_004ea16c &= 0xfff7ffff;
    m4efd = 0;
    m4efe = 0;
    m4f12 = 0;
    ext_125d58(mBuf0, 0, 0x80);
    m4e70 = (unsigned int)mBuf0;
    m4e6c = (unsigned int)mBuf0;
    ext_125d58(mBuf1, 0, 8);
    default_data_init();
    m4f04 = 0;
    m4f05 = 0;
    m4f10 = -1;
    m4f0e = -1;
    m4f86 = 0x200;
    m4f8a = 0;
    m4f88 = 0x1c0;
    m4f8c = 0;
    return 0;
}

#endif
