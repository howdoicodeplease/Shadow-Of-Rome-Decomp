// Recovered from c_vram.cpp: get_tex0 at 0x12ea90, 304 bytes.
// group3 clean C

#ifndef RECOVERED_GET_TEX0_CPP
#define RECOVERED_GET_TEX0_CPP

struct TEX_INFO {
    unsigned long tex0;      // +0x0
    unsigned char _pad_8[2];
    unsigned char psm;       // +0xa
    unsigned char _pad_b[3];
    unsigned short cbp;      // +0xe
    unsigned char _pad_10[8];
};

class classTEX_HANDLE {
public:
    TEX_INFO mTi[1];
    unsigned long get_tex0(unsigned int pix_no, unsigned int clut_no);
};

static inline unsigned short clut_adr4(unsigned short cbp, unsigned int ofs)
{
    if (cbp < 7584) {
        ofs += ((cbp & 0xf8) >> 1) | (cbp & 3);
        if (ofs >= 128) {
            return ofs + 7456;
        }
        return ((ofs << 1) & 0xfff8) + 7428 + (ofs & 3);
    }
    return cbp + ofs;
}

unsigned long classTEX_HANDLE::get_tex0(unsigned int pix_no, unsigned int clut_no)
{
    TEX_INFO *pTi;
    unsigned long tex0;
    unsigned int clut_adr;

    pTi = &mTi[pix_no];
    if (!clut_no) {
        return pTi->tex0;
    }
    tex0 = pTi->tex0 & ~((unsigned long)0x3fff << 37);
    if (pTi->psm == 19 || pTi->psm == 27) {
        clut_no <<= 2;
        if (pTi->cbp < 7584) {
            clut_no += (pTi->cbp & 0xf8) >> 1;
            if (clut_no >= 128) {
                clut_adr = clut_no + 7456;
            } else {
                clut_adr = ((clut_no << 1) & 0xfff8) + 7428;
            }
        } else {
            clut_adr = pTi->cbp + clut_no;
        }
        clut_adr = (unsigned short)clut_adr;
    } else {
        clut_adr = clut_adr4(pTi->cbp, clut_no);
    }
    return tex0 | ((unsigned long)clut_adr << 37);
}

#endif
