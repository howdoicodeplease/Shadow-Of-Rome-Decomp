// classSALVO_CHECK::init  0x3b0e70  (188 bytes)  from c_salvo_check.cpp
// Zeroes the state bytes at +0x71d-0x71f, +0x721-0x72e, +4, +0 and +0x711,
// then fills the byte array at +0x730 with zero and the u16 array at +0x830
// with one for all 256 entries.  The shared loop must be a single
// `for (i = 0; i < 256; i++) { m730[i] = 0; m830[i] = 1; }`; MWCC unrolls it
// by 8 (four sb/sh pairs per half) exactly like retail.  The store order
// matters: retail zeroes +0x72c-+0x72e after +0x711, not with the +0x721
// run.

class classSALVO_CHECK {
public:
    unsigned int m0;
    unsigned char m4;
    char pad0[0x711 - 5];
    unsigned char m711;
    char pad1[0x71d - 0x712];
    unsigned char m71d;
    unsigned char m71e;
    unsigned char m71f;
    char pad2[0x721 - 0x720];
    unsigned char m721;
    unsigned char m722;
    unsigned char m723;
    unsigned char m724;
    unsigned char m725;
    unsigned char m726;
    unsigned char m727;
    unsigned char m728;
    unsigned char m729;
    unsigned char m72a;
    unsigned char m72b;
    unsigned char m72c;
    unsigned char m72d;
    unsigned char m72e;
    char pad3[0x730 - 0x72f];
    unsigned char m730[256];
    unsigned short m830[256];
    void init();
};

void classSALVO_CHECK::init()
{
    m71d = 0;
    m71e = 0;
    m71f = 0;
    m721 = 0;
    m722 = 0;
    m723 = 0;
    m724 = 0;
    m725 = 0;
    m726 = 0;
    m727 = 0;
    m728 = 0;
    m729 = 0;
    m72a = 0;
    m72b = 0;
    m4 = 0;
    m0 = 0;
    m711 = 0;
    m72c = 0;
    m72d = 0;
    m72e = 0;
    for (int i = 0; i < 256; i++) {
        m730[i] = 0;
        m830[i] = 1;
    }
}
