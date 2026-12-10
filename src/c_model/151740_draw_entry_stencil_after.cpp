// Recovered from c_model.cpp: draw_entry_stencil_after at 0x151740, 972 bytes.
// tools thread clean C

#ifndef RECOVERED_DRAW_ENTRY_STENCIL_AFTER_CPP
#define RECOVERED_DRAW_ENTRY_STENCIL_AFTER_CPP

// classMODEL::draw_entry_stencil_after 0x151740 (c_model.cpp), written clean from retail.

struct QWORD { unsigned long I64[2]; } __attribute__((aligned(16)));

struct sceGsTex0 {
    unsigned long TBP0:14;
    unsigned long TBW:6;
    unsigned long PSM:6;
    unsigned long TW:4;
    unsigned long TH:4;
    unsigned long TCC:1;
    unsigned long TFX:2;
    unsigned long CBP:14;
    unsigned long CPSM:4;
    unsigned long CSM:1;
    unsigned long CSA:5;
    unsigned long CLD:3;
};

struct MD_STENCIL_TO_FRAME_TRANS {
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
    QWORD Alpha;
    QWORD Rgbaq;
    QWORD Pd[41];
    QWORD Test2;
    QWORD Zbuf2;
    unsigned long EndTag;
    unsigned int EndVif[2];
};

class classMODEL {
public:
    unsigned char _pad_0[304];
    unsigned char mFade_alpha; // +0x130
    void draw_entry_stencil_after(MD_STENCIL_TO_FRAME_TRANS *pFrame);
};

extern sceGsTex0 DAT_004ec4a8;

void classMODEL::draw_entry_stencil_after(MD_STENCIL_TO_FRAME_TRANS *pFrame)
{
    QWORD *pPd;
    int x;

    pFrame->DmaTag = 0x10000035;
    pFrame->Vif[0] = 0;
    pFrame->Vif[1] = 0x50000035;
    pFrame->GifTag.I64[0] = 0x8034 | (1UL << 60);
    pFrame->GifTag.I64[1] = 0xe;
    pFrame->Frame.I64[0] = (long)(int)(DAT_004ec4a8.TBP0 * 64 / 2048) | (8UL << 16);
    pFrame->Frame.I64[1] = 0x4c;
    pFrame->Test.I64[0] = 0x5000d;
    pFrame->Test.I64[1] = 0x47;
    pFrame->Zbuf.I64[0] = 0x310000b0 | (1UL << 32);
    pFrame->Zbuf.I64[1] = 0x4e;
    pFrame->Prim.I64[0] = 0x156;
    pFrame->Prim.I64[1] = 0;
    pFrame->Tex0.I64[0] = 0x24020f00 | (6UL << 32);
    pFrame->Tex0.I64[1] = 6;
    pFrame->Tex1.I64[0] = 0;
    pFrame->Tex1.I64[1] = 0x14;
    pFrame->Texflush.I64[0] = 0;
    pFrame->Texflush.I64[1] = 0x3f;
    pFrame->Alpha.I64[0] = 0x64 | ((unsigned long)mFade_alpha << 32);
    pFrame->Alpha.I64[1] = 0x42;
    pFrame->Rgbaq.I64[0] = 0x80808080 | (128UL << 32);
    pFrame->Rgbaq.I64[1] = 1;
    pPd = pFrame->Pd;
    for (x = 0; x < 512; x += 64) {
        pPd->I64[0] = (unsigned long)x | ((unsigned long)(x + 63) << 16) | (0xdfUL << 48);
        pPd->I64[1] = 0x40;
        pPd++;
        pPd->I64[0] = 0x80008;
        pPd->I64[1] = 3;
        pPd++;
        pPd->I64[0] = 0x79007000 | (0x80fffff7UL << 32);
        pPd->I64[1] = 4;
        pPd++;
        pPd->I64[0] = 0xe082008;
        pPd->I64[1] = 3;
        pPd++;
        pPd->I64[0] = 0x87009000 | (0x80fffff7UL << 32);
        pPd->I64[1] = 4;
        pPd++;
    }
    pPd[0].I64[0] = 0x1ff0000 | (0xdfUL << 48);
    pPd[0].I64[1] = 0x40;
    pFrame->Test2.I64[0] = 0x5020b;
    pFrame->Test2.I64[1] = 0x47;
    pFrame->Zbuf2.I64[0] = 0x310000b0;
    pFrame->Zbuf2.I64[1] = 0x4e;
    pFrame->EndTag = 0x70000000;
    pFrame->EndVif[0] = 0;
    pFrame->EndVif[1] = 0;
}

#endif
