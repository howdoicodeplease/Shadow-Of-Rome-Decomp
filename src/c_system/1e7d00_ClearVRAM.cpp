// Recovered from c_system.cpp: ClearVRAM at 0x1e7d00, 508 bytes.
// small clean C

// ClearVRAM at 0x1e7d00, 508 bytes.
// Builds a GIF packet that sets up a full 640x512 32-bit frame and draws one
// sprite in colour (r, g, b, a) over it, sends it on the GIF DMA channel and
// waits for it to finish.

#ifndef RECOVERED_CLEARVRAM_CPP
#define RECOVERED_CLEARVRAM_CPP

struct sceGifPacket {
    unsigned int *pCurrent;
    unsigned int *pBase;
    unsigned long *pTag;
};

extern unsigned char DAT_004f5b00[];

extern "C" void sceGifPkInit(sceGifPacket *, void *);
extern "C" void sceGifPkReset(sceGifPacket *);
extern "C" void sceGifPkAddGsData(sceGifPacket *, unsigned long);
extern "C" void sceGifPkEnd(sceGifPacket *);
extern "C" int sceGifPkTerminate(sceGifPacket *);
extern "C" void sceDmaSendN(void *, void *, int);
extern "C" int sceGsSyncPath(int, int);

void ClearVRAM(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
{
    sceGifPacket gif_pkt;

    sceGifPkInit(&gif_pkt, (void *)((unsigned int)DAT_004f5b00 | 0x20000000));
    sceGifPkReset(&gif_pkt);
    sceGifPkAddGsData(&gif_pkt, 0x100000000000800aUL);
    sceGifPkAddGsData(&gif_pkt, 0xe);
    sceGifPkAddGsData(&gif_pkt, 1);
    sceGifPkAddGsData(&gif_pkt, 0x1a);
    sceGifPkAddGsData(&gif_pkt, 0x100000);
    sceGifPkAddGsData(&gif_pkt, 0x4c);
    sceGifPkAddGsData(&gif_pkt, 0x1310000b0UL);
    sceGifPkAddGsData(&gif_pkt, 0x4e);
    sceGifPkAddGsData(&gif_pkt, 0);
    sceGifPkAddGsData(&gif_pkt, 0x18);
    sceGifPkAddGsData(&gif_pkt, 0x0400000004000000UL);
    sceGifPkAddGsData(&gif_pkt, 0x40);
    sceGifPkAddGsData(&gif_pkt, 0x30000);
    sceGifPkAddGsData(&gif_pkt, 0x47);
    sceGifPkAddGsData(&gif_pkt, 6);
    sceGifPkAddGsData(&gif_pkt, 0);
    sceGifPkAddGsData(&gif_pkt, (unsigned long)r | (unsigned long)g << 8 |
                                    (unsigned long)b << 16 | (unsigned long)a << 24 |
                                    (unsigned long)0x3f800000 << 32);
    sceGifPkAddGsData(&gif_pkt, 1);
    sceGifPkAddGsData(&gif_pkt, 0);
    sceGifPkAddGsData(&gif_pkt, 4);
    sceGifPkAddGsData(&gif_pkt, 0x40004000);
    sceGifPkAddGsData(&gif_pkt, 4);
    sceGifPkEnd(&gif_pkt);
    sceDmaSendN((void *)0x1000a000, (void *)((unsigned int)gif_pkt.pBase & 0x0fffffff),
                sceGifPkTerminate(&gif_pkt));
    sceGsSyncPath(0, 0);
}

#endif
