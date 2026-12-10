// Recovered from c_config.cpp: init at 0x2fc250, 288 bytes.
// exact; short x with -= keeps 416 in a saved reg

#ifndef RECOVERED_INIT_CPP
#define RECOVERED_INIT_CPP

typedef int sceVu0IVECTOR[4] __attribute__((aligned(16)));

class classMESSAGE {
public:
    int get_print_size(int *, unsigned short, unsigned char, unsigned int);
};

class classCONFIG {
public:
    unsigned int m0;
    unsigned char m4;
    unsigned char m5;
    unsigned char m6;
    unsigned char m7;
    unsigned char m8;
    unsigned char m9;
    unsigned char ma;
    unsigned char mb;
    unsigned char mc;
    unsigned char md;
    char pade[2];
    short m10;
    short m12;
    void init();
};

extern classMESSAGE DAT_004f0830;
extern unsigned char DAT_0055140f;
extern unsigned char DAT_00551404;

void classCONFIG::init()
{
    sceVu0IVECTOR size;
    short x;

    m4 = 0;
    m5 = 0;
    m6 = 0;
    m7 = 0;
    m8 = 0;
    m9 = 0;
    ma = 0;
    mb = 0;
    mc = 0;
    md = 0;
    m0 = 0;
    x = 416;
    DAT_004f0830.get_print_size(size, 679, DAT_0055140f ? 3 : 0, (DAT_00551404 != 1 ? 0x99 : 0x88) | 0xc00);
    x -= size[2];
    m12 = x;
    DAT_004f0830.get_print_size(size, 680, DAT_0055140f ? 3 : 0, (DAT_00551404 != 1 ? 0x99 : 0x88) | 0xc00);
    x -= size[2] + 36;
    m10 = x;
}

#endif
