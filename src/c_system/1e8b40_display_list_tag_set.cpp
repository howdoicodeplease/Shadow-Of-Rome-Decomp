// Recovered from c_system.cpp: display_list_tag_set at 0x1e8b40, 212 bytes.
// big10 clean C; uses #pragma opt_propagation off/reset

// Recovered from c_system.cpp: classSYSTEM::display_list_tag_set at 0x1e8b40.
// Builds a 4-qword packet (DMA cnt tag, A+D GIF tag, the caller's register
// qword and a closing qword) in the packet buffer and enters it into the
// system display list at the given depth.

#ifndef RECOVERED_DISPLAY_LIST_TAG_SET_CPP
#define RECOVERED_DISPLAY_LIST_TAG_SET_CPP

class QWORD {
public:
    unsigned long I64[2];
};

class classDISPLAY_LIST {
public:
    void entry(void *pTop, void *pEnd, unsigned int depth);
};

class classSYSTEM {
public:
    unsigned char _pad_0[0x23b0];
    classDISPLAY_LIST mDisplay_list;    // +0x23b0
    QWORD *display_list_tag_set(QWORD *pTag, unsigned int depth);
};

extern unsigned int DAT_004ecd3c;
extern unsigned int DAT_004ecd40;

#pragma opt_propagation off

static inline void *packet_alloc(unsigned int size)
{
    unsigned int p = (DAT_004ecd3c + 15) & ~15;
    if (p + size > DAT_004ecd40) {
        return 0;
    }
    DAT_004ecd3c = p + size;
    return (void *)p;
}

QWORD *classSYSTEM::display_list_tag_set(QWORD *pTag, unsigned int depth)
{
    QWORD *pPacket_dma_tag;
    QWORD *pPacket_gif_tag;
    QWORD *pPd;

    pPd = (QWORD *)packet_alloc(64);
    pPacket_dma_tag = pPd;
    pPacket_gif_tag = pPd + 1;
    pPd += 2;
    pPd->I64[0] = pTag->I64[0];
    pPd->I64[1] = pTag->I64[1];
    pPacket_dma_tag->I64[0] = 0x10000002;
    ((unsigned int *)pPacket_dma_tag)[2] = 0;
    ((unsigned int *)pPacket_dma_tag)[3] = 0x50000002;
    pPacket_gif_tag->I64[0] = 0x1000000000008001;
    pPacket_gif_tag->I64[1] = 14;
    pPd[1].I64[0] = 0x70000000;
    ((unsigned int *)&pPd[1])[2] = 0;
    ((unsigned int *)&pPd[1])[3] = 0;
    mDisplay_list.entry(pPacket_dma_tag, &pPd[1], depth);
    return pPacket_dma_tag;
}

#pragma opt_propagation reset

#endif
