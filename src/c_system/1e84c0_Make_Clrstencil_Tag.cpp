// Recovered from c_system.cpp: Make_Clrstencil_Tag at 0x1e84c0, 400 bytes.
// fable clean C (3.0b50); uses #pragma opt_propagation off/reset

// Recovered from c_system.cpp: Make_Clrstencil_Tag at 0x1e84c0.
// Writes a GS packet that clears the stencil (destination alpha) plane:
// switches FRAME to the given write mask, disables Z writes, sets the
// scissor, draws a full-screen sprite in the given colour, then restores
// FRAME, TEST, ZBUF and SCISSOR. Ends with a DMA end tag, which it returns.
// The values written twice are locals assigned at their first use; their
// declaration order sets the register each one gets.

#ifndef RECOVERED_MAKE_CLRSTENCIL_TAG_CPP
#define RECOVERED_MAKE_CLRSTENCIL_TAG_CPP

class QWORD {
public:
    unsigned long I64[2];
};

struct SYSTEM_GS_ENV {
    unsigned char _pad_0[0x20];
    unsigned long frame1;           // +0x20
};

extern SYSTEM_GS_ENV *DAT_004ec27c;

#pragma opt_propagation off

QWORD *Make_Clrstencil_Tag(QWORD *pSig_st, unsigned int color, unsigned int mask)
{
    QWORD *pSig;
    unsigned long frame_reg;
    unsigned long test_reg;
    unsigned long one;
    unsigned long zbuf;
    unsigned long zbuf_reg;
    unsigned long scissor;
    unsigned long scissor_reg;

    pSig = pSig_st;
    pSig[0].I64[0] = 0x1000000c;
    ((unsigned int *)&pSig[0])[2] = 0;
    ((unsigned int *)&pSig[0])[3] = 0x5000000c;
    pSig[1].I64[0] = 0x100340000000800b;
    pSig[1].I64[1] = 14;
    pSig += 2;
    pSig[0].I64[0] = (unsigned long)0x78 | ((unsigned long)8 << 16) | ((unsigned long)0 << 24) | ((unsigned long)mask << 32);
    pSig[0].I64[1] = (frame_reg = 0x4c);
    pSig[1].I64[0] = 0x30802;
    pSig[1].I64[1] = (test_reg = 0x47);
    pSig += 2;
    pSig[0].I64[0] = (zbuf = (unsigned long)0xb0 | ((unsigned long)0x31 << 24)) | ((unsigned long)(one = 1) << 32);
    pSig[0].I64[1] = (zbuf_reg = 0x4e);
    pSig[1].I64[0] = (scissor = (unsigned long)0 | ((unsigned long)0x1ff << 16) | ((unsigned long)0 << 32) | ((unsigned long)0xdf << 48));
    pSig[1].I64[1] = (scissor_reg = 0x40);
    pSig += 2;
    pSig[0].I64[0] = (unsigned long)(color & 0xff) | ((unsigned long)((color >> 8) & 0xff) << 8) |
                     ((unsigned long)((color >> 16) & 0xff) << 16) | ((unsigned long)((color >> 24) & 0xff) << 24) |
                     ((unsigned long)0x3f800000 << 32);
    pSig[0].I64[1] = one;
    pSig[1].I64[0] = (unsigned long)0 | ((unsigned long)0 << 16) | ((unsigned long)0 << 32) | ((unsigned long)0xff << 56);
    pSig[1].I64[1] = 4;
    pSig += 2;
    pSig[0].I64[0] = (unsigned long)0xfff0 | ((unsigned long)0xfff0 << 16) | ((unsigned long)0 << 32) | ((unsigned long)0xff << 56);
    pSig[0].I64[1] = 4;
    pSig[1].I64[0] = DAT_004ec27c->frame1;
    pSig[1].I64[1] = frame_reg;
    pSig += 2;
    pSig[0].I64[0] = 0x517fd;
    pSig[0].I64[1] = test_reg;
    pSig[1].I64[0] = zbuf;
    pSig[1].I64[1] = zbuf_reg;
    pSig += 2;
    pSig[0].I64[0] = scissor;
    pSig[0].I64[1] = scissor_reg;
    pSig[1].I64[0] = 0x70000000;
    ((unsigned int *)&pSig[1])[2] = 0;
    ((unsigned int *)&pSig[1])[3] = 0;
    return &pSig[1];
}

#pragma opt_propagation reset

#endif
