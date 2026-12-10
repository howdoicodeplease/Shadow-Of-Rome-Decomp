// Recovered from c_md_sys.cpp: ot_semi_entry_prim at 0x149c60, 200 bytes.
// classMD_SYS::ot_semi_entry_prim

#ifndef RECOVERED_OT_SEMI_ENTRY_PRIM_CPP
#define RECOVERED_OT_SEMI_ENTRY_PRIM_CPP

class QWORD {
public:
    unsigned int w[4];
};

class MD_PARTS_ENV_BACK;

struct DMA_SEND {
    unsigned int tag0;
    unsigned int tag1;
    unsigned int *pStart;
    QWORD *pNext;
};

class classSYSTEM {
public:
    void *packet_malloc(unsigned int);
};

class classPRIM_OT {
public:
    void entry(void *, unsigned int);
};

class classMD_SYS {
public:
    void ot_semi_entry_prim(unsigned int *pStart, unsigned int *pEnd, unsigned int depth);
};

extern classSYSTEM DAT_004ea140;
extern classPRIM_OT DAT_004f07f0;
extern MD_PARTS_ENV_BACK DAT_004d35d0;

void set_parts_env_back(QWORD *, MD_PARTS_ENV_BACK *);

void classMD_SYS::ot_semi_entry_prim(unsigned int *pStart, unsigned int *pEnd, unsigned int depth)
{
    DMA_SEND *pDma;
    QWORD *pTag;

    pDma = (DMA_SEND *)DAT_004ea140.packet_malloc(16);
    pTag = (QWORD *)DAT_004ea140.packet_malloc(32);
    pDma->tag0 = 0x80000000;
    pDma->tag1 = 0x08080000;
    pDma->pStart = pStart;
    set_parts_env_back(pTag, &DAT_004d35d0);
    *(unsigned long *)pEnd = ((unsigned long)pTag & 0xfffffff) << 32 | 0x20000000;
    pDma->pNext = pTag + 1;
    DAT_004f07f0.entry(pDma, depth >> 14);
}

#endif
