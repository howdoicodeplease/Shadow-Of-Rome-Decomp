// Recovered from c_system.cpp: Make_Bitbltbuf_Tag at 0x1e8650, 248 bytes.
// big10 clean C; uses #pragma opt_propagation off/reset around the function

// Recovered from c_system.cpp: Make_Bitbltbuf_Tag at 0x1e8650.
// Writes a local-to-local GS transfer packet: DMA cnt tag, A+D GIF tag,
// BITBLTBUF/TRXPOS/TRXREG/TRXDIR, TEXFLUSH, and a closing end tag. Returns
// the end tag.

#ifndef RECOVERED_MAKE_BITBLTBUF_TAG_CPP
#define RECOVERED_MAKE_BITBLTBUF_TAG_CPP

class QWORD {
public:
    unsigned long I64[2];
};

#pragma opt_propagation off
QWORD *Make_Bitbltbuf_Tag(QWORD *pSig_st, unsigned int sbp, unsigned int dbp, unsigned int bw,
                          unsigned int psm, unsigned int width, unsigned int height)
{
    QWORD *pSig;

    pSig = pSig_st;
    pSig[0].I64[0] = 0x10000006;
    ((unsigned int *)&pSig[0])[2] = 0;
    ((unsigned int *)&pSig[0])[3] = 0x50000006;
    pSig[1].I64[0] = 0x1000000000008005;
    pSig[1].I64[1] = 14;
    pSig += 2;
    pSig[0].I64[0] = (unsigned long)sbp | ((unsigned long)bw << 16) | ((unsigned long)psm << 24) |
                     ((unsigned long)dbp << 32) | ((unsigned long)bw << 48) | ((unsigned long)psm << 56);
    pSig[0].I64[1] = 0x50;
    pSig[1].I64[0] = 0;
    pSig[1].I64[1] = 0x51;
    pSig += 2;
    pSig[0].I64[0] = (unsigned long)width | ((unsigned long)height << 32);
    pSig[0].I64[1] = 0x52;
    pSig[1].I64[0] = 2;
    pSig[1].I64[1] = 0x53;
    pSig += 2;
    pSig[0].I64[0] = 0;
    pSig[0].I64[1] = 0x3f;
    pSig[1].I64[0] = 0x70000000;
    ((unsigned int *)&pSig[1])[2] = 0;
    ((unsigned int *)&pSig[1])[3] = 0;
    return &pSig[1];
}

#pragma opt_propagation reset

#endif
