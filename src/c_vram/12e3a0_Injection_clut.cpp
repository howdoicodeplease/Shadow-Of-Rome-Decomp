// Recovered from c_vram.cpp: Injection_clut at 0x12e3a0, 1188 bytes.
// natural C: 8-bit loop is pixcel = p_width * h + w before the clut statement and a plain pPixcel[pixcel] store; 4-bit shift term spelled (h & 2) << 1

#ifndef RECOVERED_INJECTION_CLUT_CPP
#define RECOVERED_INJECTION_CLUT_CPP

// Injection_clut at 0x12e3a0 (c_vram.cpp). Copies each CLUT of an OIM file
// into the free rows of its pixel image (the GS block-swizzled CSM1 layout:
// nibbles for a 4-bit image, bytes for an 8-bit one) and points the texture
// info at the CLUT rows, so the CLUT is uploaded with the image.

class OIM_HEADER {
public:
    signed char Oim_head[4];
    unsigned int File_size;
    unsigned char Group;
    unsigned char Id;
    unsigned char Type;
    unsigned char Pix_num;
    unsigned char Clut_num;
    unsigned char Trans_flg;
    unsigned char Trans_page;
    unsigned char padding[1];
};

class PIX_HEADER {
public:
    unsigned int Ofs;
    unsigned int Size;
    unsigned char Width;
    unsigned char Height;
    unsigned char Depth;
    unsigned char Mipmap_level;
    unsigned char Use_clut_group;
    unsigned char padding[3];
};

class CLUT_HEADER {
public:
    unsigned int Ofs;
    unsigned int Size;
    unsigned char Depth;
    unsigned char Num;
    unsigned char padding[6];
};

class TEX_INFO {
public:
    unsigned char _pad_0[8];
    unsigned short Clut_top;        // +0x8
    unsigned char _pad_a[3];
    unsigned char Clut_num;         // +0xd
    short Clut_vtop;                // +0xe
    unsigned char Flag;             // +0x10
};

void Injection_clut(TEX_INFO *pTi, OIM_HEADER *pOh)
{
    PIX_HEADER *pPh;
    CLUT_HEADER *pCh;
    int Clut_group;
    unsigned int clut_vtop;
    unsigned char *pPixcel;
    unsigned int *pClut;
    int pixcel;
    int clut;
    int h;
    int w;
    int p_width;

    pPh = (PIX_HEADER *)(pOh + 1);
    pCh = (CLUT_HEADER *)(pPh + pOh->Pix_num);
    clut_vtop = pTi->Clut_top;
    for (Clut_group = -1; Clut_group < pPh->Use_clut_group; Clut_group++, pCh++) {
        p_width = 1 << pPh->Width;
        switch (pPh->Depth) {
        case 20:
        case 36:
        case 44:
            pPixcel = (unsigned char *)pOh + pPh->Ofs;
            pClut = (unsigned int *)((unsigned char *)pOh + pCh->Ofs);
            for (h = 0; h < pCh->Num * 4; h++) {
                for (w = 0; w < 32; w++) {
                    pixcel = (p_width * ((h & 3) + (h & 4) * 4) + w) / 2;
                    clut = (((h & 2) * 2 + w) & 7) + ((h & 1) + ((h & 4) >> 1)) * 8;
                    pPixcel[pixcel] = ((15 << (((w ^ 1) & 1) * 4)) & pPixcel[pixcel])
                        | (((pClut[clut] >> ((w & 8) + (((h & 2) << 1) + (w & 0x10)))) & 0xf) << ((w & 1) * 4));
                }
            }
            break;
        case 19:
        case 27:
            pPixcel = (unsigned char *)pOh + pPh->Ofs;
            pClut = (unsigned int *)((unsigned char *)pOh + pCh->Ofs);
            for (h = 0; h < 32; h++) {
                for (w = 0; w < 32; w++) {
                    pixcel = p_width * h + w;
                    clut = ((w & 0x10) >> 1) + ((((w + (h & 2) * 2 + (h & 4)) & 7)) + (((h & 1) + ((h & 0x1c) >> 1)) << 4));
                    pPixcel[pixcel] = pClut[clut] >> (((w & 8) << 1) + (h & 2) * 4);
                }
            }
            break;
        }
        pTi->Flag |= 8;
        pTi->Clut_vtop = clut_vtop;
        clut_vtop += 256;
        pTi->Clut_num = pCh->Num;
    }
}

#endif
