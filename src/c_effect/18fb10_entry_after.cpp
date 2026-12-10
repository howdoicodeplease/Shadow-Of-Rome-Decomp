// Recovered from c_effect.cpp: entry_after at 0x18fb10, 320 bytes.
// classEFC_SYS::entry_after: stencil clear packets for effect passes

#ifndef RECOVERED_ENTRY_AFTER_CPP
#define RECOVERED_ENTRY_AFTER_CPP

class QWORD {
public:
    unsigned long I64[2];
};

struct DMA_SEND {
    unsigned int tag0;
    unsigned int tag1;
    QWORD *pStart;
    QWORD *pEnd;
};

class classSYSTEM {
public:
    void *packet_malloc(unsigned int);
};

class classPRIM_OT {
public:
    void entry(void *, unsigned int);
    void entry(void *);
};

class classEFC_SYS {
public:
    unsigned char _pad_0[24];
    unsigned int mEfc_ctrl_flag; // +0x18
    void entry_after(void);
};

extern classSYSTEM DAT_004ea140;
extern classPRIM_OT DAT_004f07f0;
extern classPRIM_OT DAT_004f0810;

QWORD *Make_Bitbltbuf_Tag(QWORD *, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
QWORD *Make_Clrstencil_Tag(QWORD *, unsigned int, unsigned int);

void classEFC_SYS::entry_after(void)
{
    QWORD *pStart;
    QWORD *pEnd;
    DMA_SEND *pDma;

    if (mEfc_ctrl_flag & 1) {
        pDma = (DMA_SEND *)DAT_004ea140.packet_malloc(352);
        if (pDma) {
            pStart = (QWORD *)(pDma + 1);
            pEnd = Make_Bitbltbuf_Tag(pStart, 1792, 3840, 8, 0, 512, 224);
            pEnd = Make_Clrstencil_Tag(pEnd, 0x80000000, 0xffffff);
            pDma->tag0 = 0x80000000;
            pDma->tag1 = 0x08080000;
            pDma->pStart = pStart;
            pDma->pEnd = pEnd;
            DAT_004f07f0.entry(pDma, 1023);
        }
    }
    if (mEfc_ctrl_flag & 2) {
        pDma = (DMA_SEND *)DAT_004ea140.packet_malloc(352);
        if (pDma) {
            pStart = (QWORD *)(pDma + 1);
            pEnd = Make_Bitbltbuf_Tag(pStart, 1792, 3840, 8, 0, 512, 224);
            pEnd = Make_Clrstencil_Tag(pEnd, 0x80000000, 0xffffff);
            pDma->tag0 = 0x80000000;
            pDma->tag1 = 0x08080000;
            pDma->pStart = pStart;
            pDma->pEnd = pEnd;
            DAT_004f0810.entry(pDma);
        }
    }
}

#endif
