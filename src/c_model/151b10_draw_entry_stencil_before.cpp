// Recovered from c_model.cpp: draw_entry_stencil_before at 0x151b10, 1036 bytes.

// Recovered from c_model.cpp: draw_entry_stencil_before at 0x151b10, 1036 bytes.
// classMODEL::draw_entry_stencil_before: builds the object-to-stencil packet
// (DMA/VIF header, GS registers, eight 64-pixel column strips, ref tag to the
// scene stencil environment and a next tag to mpTag_start). Written in the
// style of its registered sibling draw_entry_stencil_after (0x151740); the
// x loop is unrolled by the compiler and keeps the pPd increments. Byte-exact.

#ifndef RECOVERED_DRAW_ENTRY_STENCIL_BEFORE_CPP
#define RECOVERED_DRAW_ENTRY_STENCIL_BEFORE_CPP

struct QWORD { unsigned long I64[2]; } __attribute__((aligned(16)));

struct MD_OBJ_TO_STENCIL_TRANS {
    unsigned long DmaTag;
    unsigned int Vif[2];
    QWORD GifTag;
    QWORD Frame;
    QWORD Test;
    QWORD Zbuf;
    QWORD Prim;
    QWORD Tex0;
    QWORD Tex1;
    QWORD Texflush;
    QWORD Rgbaq;
    QWORD Pd[41];
    QWORD Test2;
    QWORD Zbuf2;
    unsigned long RefTag;
    unsigned int RefVif[2];
    unsigned long NextTag;
    unsigned int NextVif[2];
};

class classMODEL {
public:
    unsigned char _pad_0[0x148];
    unsigned long *mpTag_start;     // +0x148
    void draw_entry_stencil_before(MD_OBJ_TO_STENCIL_TRANS *pStncl);
};

extern "C" unsigned char Scene[];
extern "C" unsigned char System[];

void classMODEL::draw_entry_stencil_before(MD_OBJ_TO_STENCIL_TRANS *pStncl)
{
    QWORD *pPd;
    int x;

    pStncl->DmaTag = 0x10000034;
    pStncl->Vif[0] = 0x10000000;
    pStncl->Vif[1] = 0x50000034;
    pStncl->GifTag.I64[0] = 0x8033 | (1UL << 60);
    pStncl->GifTag.I64[1] = 0xe;
    pStncl->Frame.I64[0] = 0x80078;
    pStncl->Frame.I64[1] = 0x4c;
    pStncl->Test.I64[0] = 0x30000;
    pStncl->Test.I64[1] = 0x47;
    pStncl->Zbuf.I64[0] = 0x310000b0 | (1UL << 32);
    pStncl->Zbuf.I64[1] = 0x4e;
    pStncl->Prim.I64[0] = 0x116;
    pStncl->Prim.I64[1] = 0;
    pStncl->Tex0.I64[0] = 0x24020000 | (6UL << 32);
    pStncl->Tex0.I64[1] = 6;
    pStncl->Tex1.I64[0] = 0;
    pStncl->Tex1.I64[1] = 0x14;
    pStncl->Texflush.I64[0] = 0;
    pStncl->Texflush.I64[1] = 0x3f;
    pStncl->Rgbaq.I64[0] = 0x808080 | (128UL << 32);
    pStncl->Rgbaq.I64[1] = 1;
    pPd = pStncl->Pd;
    for (x = 0; x < 512; x += 64) {
        pPd->I64[0] = (unsigned long)x | ((unsigned long)(x + 63) << 16) | (0xdfUL << 48);
        pPd->I64[1] = 0x40;
        pPd++;
        pPd->I64[0] = 0x80008;
        pPd->I64[1] = 3;
        pPd++;
        pPd->I64[0] = 0x79007000 | (0xffffffffUL << 32);
        pPd->I64[1] = 4;
        pPd++;
        pPd->I64[0] = 0xe082008;
        pPd->I64[1] = 3;
        pPd++;
        pPd->I64[0] = 0x87009000 | (0xffffffffUL << 32);
        pPd->I64[1] = 4;
        pPd++;
    }
    pPd[0].I64[0] = 0x1ff0000 | (0xdfUL << 48);
    pPd[0].I64[1] = 0x40;
    pStncl->Test2.I64[0] = 0x5020b;
    pStncl->Test2.I64[1] = 0x47;
    pStncl->Zbuf2.I64[0] = 0x310000b0;
    pStncl->Zbuf2.I64[1] = 0x4e;
    pStncl->RefTag = ((unsigned long)(unsigned int)(Scene + System[0xa] * 336 + 32) & 0xfffffff) << 32 | 0x30000008;
    pStncl->RefVif[0] = 0x01000404;
    pStncl->RefVif[1] = 0x6c0803f0;
    pStncl->NextTag = ((unsigned long)(unsigned int)mpTag_start & 0xfffffff) << 32 | 0x20000000;
    pStncl->NextVif[0] = 0;
    pStncl->NextVif[1] = 0;
}

#endif
