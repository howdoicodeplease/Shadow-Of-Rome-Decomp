// Recovered from c_vram.cpp: make_frame_reload_packet at 0x12fcb0, 500 bytes.
// group3 clean C

#ifndef RECOVERED_MAKE_FRAME_RELOAD_PACKET_CPP
#define RECOVERED_MAKE_FRAME_RELOAD_PACKET_CPP

// classVRAM::make_frame_reload_packet at 0x12fcb0 (c_vram.cpp).

class classSYSTEM {
public:
    void *packet_malloc(unsigned int size);
};

typedef __int128 u_long128;

struct sceGifTag { unsigned long d0; unsigned long d1; };
struct sceGsBitbltbuf { unsigned long d; };
struct sceGsTrxpos { unsigned long d; };
struct sceGsTrxreg { unsigned long d; };
struct sceGsTrxdir { unsigned long d; };
struct sceGsLoadImage {
    sceGifTag giftag0;
    sceGsBitbltbuf bitbltbuf;
    long bitbltbufaddr;
    sceGsTrxpos trxpos;
    long trxposaddr;
    sceGsTrxreg trxreg;
    long trxregaddr;
    sceGsTrxdir trxdir;
    long trxdiraddr;
    sceGifTag giftag1;
} __attribute__((aligned(16)));

class QWORD {
public:
    unsigned long I64[2];
} __attribute__((aligned(16)));

struct _TEX_TRANS_WK {
    _TEX_TRANS_WK *pNext;
    unsigned int kind;
    unsigned int PAD[2];
    QWORD dma_cmd;
    sceGsLoadImage loadimage;
    QWORD dma_ref;
    QWORD dma_next;
};

struct FRAME_INFO {
    unsigned char Be_flg;
    unsigned char Id;
    unsigned char pad2[0x34 - 2];
    _TEX_TRANS_WK *pTex_trans_top;
    char pad[0x70 - 0x38];
};

class classVRAM {
public:
    FRAME_INFO mFrame_info_buf[10];
    QWORD *make_frame_reload_packet(unsigned char Frame, QWORD **ppEn);
};

extern classSYSTEM DAT_004ea140;

QWORD *classVRAM::make_frame_reload_packet(unsigned char Frame, QWORD **ppEn)
{
    unsigned int nPacket;
    QWORD *pPacket_top;
    QWORD *pPacket_end;
    _TEX_TRANS_WK *pTtrwk;
    FRAME_INFO *p = mFrame_info_buf;

    while (p->Be_flg && p->Id != Frame) {
        p++;
    }
    if (p != 0 && p->pTex_trans_top != 0) {
    nPacket = 0;
    for (pTtrwk = p->pTex_trans_top; pTtrwk; pTtrwk = pTtrwk->pNext) {
        nPacket++;
    }
    if (nPacket == 0) {
        return 0;
    }
    pPacket_top = (QWORD *)DAT_004ea140.packet_malloc((nPacket << 7) + 64);
    if (pPacket_top == 0) {
        return 0;
    }
    pPacket_end = pPacket_top;
    for (pTtrwk = p->pTex_trans_top; pTtrwk; pTtrwk = pTtrwk->pNext) {
        *(u_long128 *)pPacket_end = *(u_long128 *)&pTtrwk->dma_cmd;
        ((unsigned int *)pPacket_end)[2] = 0;
        ((unsigned int *)pPacket_end)[3] = *(unsigned short *)&pTtrwk->dma_cmd | 0x50000000;
        *(sceGsLoadImage *)(pPacket_end + 1) = pTtrwk->loadimage;
        pPacket_end = (QWORD *)((u_long128 *)pPacket_end + 7);
        *(u_long128 *)pPacket_end = *(u_long128 *)&pTtrwk->dma_ref;
        ((unsigned int *)pPacket_end)[2] = 0;
        ((unsigned int *)pPacket_end)[3] = *(unsigned short *)&pTtrwk->dma_ref | 0x50000000;
        pPacket_end++;
    }
    pPacket_end[0].I64[0] = 0x10000002;
    ((unsigned int *)pPacket_end)[2] = 0;
    ((unsigned int *)pPacket_end)[3] = 0x50000002;
    pPacket_end[1].I64[0] = 0x8001 | (0x10000000UL << 32);
    pPacket_end[1].I64[1] = 14;
    pPacket_end++;
    pPacket_end++;
    pPacket_end[0].I64[0] = 0;
    pPacket_end[0].I64[1] = 63;
    pPacket_end[1].I64[0] = 0x70000000;
    pPacket_end[1].I64[1] = 0;
    if (ppEn) {
        *ppEn = pPacket_end + 1;
    }
    return pPacket_top;
    }
    return 0;
}

#endif
