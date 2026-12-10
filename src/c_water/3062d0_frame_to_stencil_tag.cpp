// Recovered from c_water.cpp: frame_to_stencil_tag at 0x3062d0, 664 bytes.
// small clean C

// classWATER_SURFACE::frame_to_stencil_tag  0x3062d0  (664 bytes)
// Builds the GS packet that copies the frame buffer into the stencil
// buffer for the water surface: sets the alpha test, texture and frame
// registers, then draws 16 strips of 32 pixels as sprites (with a scissor
// per strip), and finally restores the scissor, test and frame registers.

#ifndef RECOVERED_FRAME_TO_STENCIL_TAG_CPP
#define RECOVERED_FRAME_TO_STENCIL_TAG_CPP

typedef unsigned int u_long128 __attribute__((mode(TI)));

struct sceVif1Packet;

struct sceGifTag {
    unsigned long NLOOP:15;
    unsigned long EOP:1;
    unsigned long pad16:16;
    unsigned long id:14;
    unsigned long PRE:1;
    unsigned long PRIM:11;
    unsigned long FLG:2;
    unsigned long NREG:4;
    unsigned long REGS0:4;
    unsigned long REGS1:4;
    unsigned long REGS2:4;
    unsigned long REGS3:4;
    unsigned long REGS4:4;
    unsigned long REGS5:4;
    unsigned long REGS6:4;
    unsigned long REGS7:4;
    unsigned long REGS8:4;
    unsigned long REGS9:4;
    unsigned long REGS10:4;
    unsigned long REGS11:4;
    unsigned long REGS12:4;
    unsigned long REGS13:4;
    unsigned long REGS14:4;
    unsigned long REGS15:4;
} __attribute__((aligned(16)));

class classWATER_SURFACE {
public:
    void frame_to_stencil_tag(sceVif1Packet *p);
};

extern unsigned long DAT_004ec4a8;

extern "C" {
void sceVif1PkOpenDirectCode(sceVif1Packet *, int);
void sceVif1PkCloseDirectCode(sceVif1Packet *);
void sceVif1PkOpenGifTag(sceVif1Packet *, u_long128);
void sceVif1PkCloseGifTag(sceVif1Packet *);
void sceVif1PkAddGsAD(sceVif1Packet *, unsigned int, unsigned long);
}

void classWATER_SURFACE::frame_to_stencil_tag(sceVif1Packet *p)
{
    sceGifTag gif_tag;
    unsigned int sc;

    sceVif1PkOpenDirectCode(p, 0);
    gif_tag.NLOOP = 0;
    gif_tag.EOP = 1;
    gif_tag.PRE = 0;
    gif_tag.FLG = 0;
    gif_tag.NREG = 1;
    gif_tag.REGS0 = 14;
    sceVif1PkOpenGifTag(p, *(u_long128 *)&gif_tag);
    sceVif1PkAddGsAD(p, 0x47, 0x33001);
    sceVif1PkAddGsAD(p, 0x3b, 0x80);
    sceVif1PkAddGsAD(p, 0x08, 0x7fc00aUL | (892UL << 32));
    sceVif1PkAddGsAD(p, 0x18, 28672UL | (30976UL << 32));
    sceVif1PkAddGsAD(p, 0x4c, 0x80078);
    sceVif1PkAddGsAD(p, 0x06, DAT_004ec4a8);
    sceVif1PkAddGsAD(p, 0x01, 0x80808080);
    sceVif1PkAddGsAD(p, 0x00, 0x116);
    for (sc = 0; sc < 512; sc += 32) {
        sceVif1PkAddGsAD(p, 0x40, (unsigned long)sc | ((unsigned long)(sc + 31) << 16) | (0xdfUL << 48));
        sceVif1PkAddGsAD(p, 0x03, 0x80008);
        sceVif1PkAddGsAD(p, 0x0d, 0x79007000);
        sceVif1PkAddGsAD(p, 0x03, 0xe082008);
        sceVif1PkAddGsAD(p, 0x05, 0x87009000);
    }
    sceVif1PkAddGsAD(p, 0x08, 0);
    sceVif1PkAddGsAD(p, 0x40, 0x1ff0000UL | (0xdfUL << 48));
    sceVif1PkAddGsAD(p, 0x47, 0x517fd);
    sceVif1PkAddGsAD(p, 0x4c, 0x80000UL | (0xff000000UL << 32));
    sceVif1PkCloseGifTag(p);
    sceVif1PkCloseDirectCode(p);
}

#endif
