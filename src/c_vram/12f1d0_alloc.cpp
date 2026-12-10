// Recovered from c_vram.cpp: alloc at 0x12f1d0, 2776 bytes.

// Recovered from c_vram.cpp: alloc at 0x12f1d0, 2776 bytes.
// clean C

// classVRAM::alloc (0x12f1d0): registers an OIM texture file in a VRAM frame
// and returns its first TEX_INFO as the handle. If the frame already holds
// the texture (same kind), its pixels and cluts are sent again in place.
// Otherwise a head and a run of TEX_INFO entries are taken, every picture
// gets VRAM pages (small pictures share a page through Fraction_size),
// cluts are mapped or injected, and the pixels are either loaded at once
// (Alloc_type 0) or queued for transfer (Alloc_type 1). Mipmap levels are
// filled from the top of the run and store their addresses as MIPTBP words.
//
// The many stack locals in retail are register pressure only: natural C
// spills the same variables.
#ifndef RECOVERED_ALLOC_CPP
#define RECOVERED_ALLOC_CPP

class classTEX_HANDLE;
class FRAME_INFO;
class QWORD;
class TEX_INFO;
class _TEX_INFO_HEAD;
class _TEX_TRANS_WK;
class _dwarf_anon_e394;
class classCLUT_MAN;
class sceGifTag;
class sceGsBitbltbuf;
class sceGsLoadImage;
class sceGsTrxdir;
class sceGsTrxpos;
class sceGsTrxreg;

// class _TEX_INFO_HEAD, DWARF record 0xb73d
class _TEX_INFO_HEAD {
public:
    unsigned char Group;
    unsigned char Id;
    unsigned char Type;
    unsigned char Frame_id;
    unsigned short Attribute;
    unsigned short Pix_num;
    void *pPix_image;
    unsigned int Tex_page_num;
    TEX_INFO *pTex_info;
    _TEX_INFO_HEAD *pNext;
};
// class QWORD, DWARF record 0xa40e
class QWORD {
public:
    unsigned long I64[2];
};
// class _dwarf_anon_e394, DWARF record 0xe394
class _dwarf_anon_e394 {
public:
    QWORD dma_tag;
    QWORD gs_tag;
    QWORD gs_signal;
};
// class FRAME_INFO, DWARF record 0xad25
class FRAME_INFO {
public:
    unsigned char Be_flg;
    unsigned char Id;
    unsigned short Size;
    unsigned int Pix_adr_head;
    unsigned int Pix_adr;
    unsigned int Pix_adr_s;
    unsigned int Fraction_size;
    unsigned int Cf_no;
    _TEX_INFO_HEAD Tex_info_head;
    _TEX_INFO_HEAD *pTex_info_tail;
    _TEX_TRANS_WK *pTex_trans_top;
    unsigned char _pad1_8[8];
    _dwarf_anon_e394 Tex_trans_finish_tag;
};
// class classCLUT_MAN, DWARF record 0xb32f
class classCLUT_MAN {
public:
    unsigned short mBase_adr;
    unsigned short mOfs;
    unsigned int mCapacity;
};
// class TEX_INFO, DWARF record 0xab7a
class TEX_INFO {
public:
    unsigned long Tex0;
    unsigned short Pix_adr;
    unsigned char Psm;
    unsigned char Width;
    unsigned char Height;
    unsigned char Clut_num;
    unsigned short Clut_adr;
    unsigned char Attribute;
    unsigned char Mip_num;
    unsigned short Mip_ofs;
    void *pTi_head;
};
// class sceGifTag, DWARF record 0xd1a6
class sceGifTag {
public:
    unsigned long NLOOP;
    unsigned long REGS0;
};
// class sceGsBitbltbuf, DWARF record 0xeb65
class sceGsBitbltbuf {
public:
    unsigned long SBP;
};
// class sceGsTrxpos, DWARF record 0xe9bb
class sceGsTrxpos {
public:
    unsigned long SSAX;
};
// class sceGsTrxreg, DWARF record 0x10085
class sceGsTrxreg {
public:
    unsigned long RRW;
};
// class sceGsTrxdir, DWARF record 0xe149
class sceGsTrxdir {
public:
    unsigned long XDR;
};
// class sceGsLoadImage, DWARF record 0xbf1f
class sceGsLoadImage {
public:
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
};
// class _TEX_TRANS_WK, DWARF record 0xbd26
class _TEX_TRANS_WK {
public:
    _TEX_TRANS_WK *pNext;
    unsigned int kind;
    unsigned int PAD[2];
    QWORD dma_cmd;
    sceGsLoadImage loadimage;
    QWORD dma_ref;
    QWORD dma_next;
};
// class classVRAM, DWARF record 0xa832
class classVRAM {
public:
    FRAME_INFO mFrame_info_buf[10];
    classCLUT_MAN mClut_frame[5];
    _TEX_INFO_HEAD mTex_info_head_buf[128];
    TEX_INFO mTex_info_buf[128];
    unsigned char _pad2_8[8];
    _TEX_TRANS_WK mTex_trans_wk[48];
    _TEX_TRANS_WK *mpTex_trans_wk_top;
    unsigned char _pad3_12[12];
    unsigned int tex_trans_set(FRAME_INFO *pFi, _TEX_INFO_HEAD *pTi_head);
    unsigned int tex_trans_set(FRAME_INFO *pFi, TEX_INFO *pTi, unsigned int pPixcel_data);
    classTEX_HANDLE *alloc(void *pAdr, unsigned char Frame, unsigned int Kind, unsigned int Alloc_type);
};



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
    unsigned char Width;
    unsigned char Height;
    unsigned char padding[6];
};

extern sceGsLoadImage DAT_004be200;
extern "C" int FUN_001014e0(void *, short, short, short, short, short, short, short);   // sceGsSetDefLoadImage
extern "C" int FlushCache(int);
extern "C" int FUN_001016c8(void *, void *);    // sceGsExecLoadImage
extern "C" int FUN_001011c8(int, int);          // sceGsSyncPath
void Mapping_oim_clut(unsigned int image_adrs, unsigned int v_adrs, unsigned int num, unsigned int mode);
void Injection_clut(TEX_INFO *pTi, OIM_HEADER *pOh);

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

static inline unsigned int clut_adr8(unsigned short cbp, unsigned int ofs)
{
    unsigned int clut_adr;

    ofs <<= 2;
    if (cbp < 7584) {
        ofs += (cbp & 0xf8) >> 1;
        if (ofs >= 128) {
            clut_adr = ofs + 7456;
        } else {
            clut_adr = ((ofs << 1) & 0xfff8) + 7428;
        }
    } else {
        clut_adr = cbp + ofs;
    }
    return clut_adr;
}

static inline _TEX_INFO_HEAD *head_search(FRAME_INFO *pFi, unsigned int Kind)
{
    _TEX_INFO_HEAD *p;

    for (p = pFi->Tex_info_head.pNext; p; p = p->pNext) {
        if ((*(unsigned int *)p & 0xffffff) == Kind)
            return p;
    }
    return 0;
}

static inline _TEX_INFO_HEAD *head_get(classVRAM *pV, FRAME_INFO *pFi)
{
    _TEX_INFO_HEAD *p;

    p = pV->mTex_info_head_buf;
    do {
        if (!(p->Attribute & 1)) {
            p->Attribute = 1;
            p->pNext = 0;
            pFi->pTex_info_tail->pNext = p;
            pFi->pTex_info_tail = p;
            return p;
        }
    } while (++p < &pV->mTex_info_head_buf[128]);
    return 0;
}

static inline TEX_INFO *info_get(classVRAM *pV, TEX_INFO *p, unsigned int num)
{
    unsigned int n = num;


    do {
        if (!(p->Attribute & 1)) {
            if (--n == 0)
                return p - num + 1;
        } else {
            n = num;
        }
    } while (++p < &pV->mTex_info_buf[128]);
    return 0;
}

static inline void load_image(unsigned char wb, unsigned char hb, unsigned int adr, short tbp, PIX_HEADER *pPh)
{
    unsigned int w = 1 << wb;
    unsigned int h = 1 << hb;
    FUN_001014e0(&DAT_004be200, tbp, (w >> 6) == 0 ? 1 : (w >> 6), pPh->Depth, 0, 0, w, h);
    FUN_001011c8(0, 0);
    FlushCache(0);
    FUN_001016c8(&DAT_004be200, (void *)adr);
    FUN_001011c8(0, 0);
}

static inline FRAME_INFO *frame_search(classVRAM *pV, unsigned int Frame)
{
    FRAME_INFO *pFi;

    for (pFi = pV->mFrame_info_buf; pFi->Be_flg && pFi->Id != Frame; pFi++)
        ;
    return pFi;
}

classTEX_HANDLE *classVRAM::alloc(void *pAdr, unsigned char Frame, unsigned int Kind, unsigned int Alloc_type)
{
    OIM_HEADER *pOh;
    unsigned char Pix_num;
    PIX_HEADER *pPh;
    CLUT_HEADER *pCh;
    _TEX_INFO_HEAD *pTi_head;
    TEX_INFO *pTi;
    TEX_INFO *pTi_up;
    TEX_INFO *pTi_down;
    unsigned int Pix_adr;
    unsigned int Clut_adr;
    unsigned int Clut_h;
    int Clut_group;
    unsigned char clut_pack;
    unsigned int Page_size;
    unsigned int al;
    unsigned int al_size;
    FRAME_INFO *pFi;

    pOh = (OIM_HEADER *)pAdr;
    pPh = (PIX_HEADER *)(pOh + 1);
    Pix_num = pOh->Pix_num;
    clut_pack = Alloc_type & 0xf0;
    pCh = (CLUT_HEADER *)(pPh + Pix_num);
    pFi = frame_search(this, Frame);
    Clut_adr = 0;
    Clut_h = 0;
    pTi_head = head_search(pFi, Kind);
    if (pTi_head) {
        if ((Alloc_type & 0xf) == 2)
            return (classTEX_HANDLE *)pTi_head->pTex_info;
        pTi = pTi_head->pTex_info;
        Clut_adr = pTi->Clut_adr;
        Clut_group = -1;
        for (; (int)Pix_num > 0; Pix_num--, pPh++, pTi++) {
            pTi->Width = pPh->Width;
            pTi->Height = pPh->Height;
            pTi->Psm = pPh->Depth;
            if (!clut_pack) {
                for (; pPh->Use_clut_group > Clut_group; Clut_group++, pCh++) {
                    unsigned int image;
                    unsigned int v_adrs;
                    unsigned int num;

                    pTi->Clut_adr = Clut_adr;
                    image = (unsigned int)pOh + pCh->Ofs;
                    num = pCh->Height;
                    v_adrs = pTi->Clut_adr;
                    switch (pPh->Depth) {
                    case 20:
                    case 36:
                    case 44:
                        Mapping_oim_clut(image, v_adrs, num, 0);
                        break;
                    case 19:
                    case 27:
                        Mapping_oim_clut(image, v_adrs, num, 1);
                        num <<= 2;
                        break;
                    default:
                        num = 0;
                        break;
                    }
                    pTi->Clut_num = pCh->Height;
                    Clut_adr += num;
                }
            } else {
                Injection_clut(pTi, pOh);
            }
            load_image(pPh->Width, pPh->Height, (unsigned int)pOh + pPh->Ofs, pTi->Pix_adr, pPh);
            pTi->Tex0 = (pTi->Tex0 & 0xfffffffc00000000) |
                ((unsigned long)pTi->Pix_adr | ((long)((1 << pTi->Width) >> 6) << 14) | ((unsigned long)pTi->Psm << 20) |
                 ((unsigned long)pTi->Width << 26) | ((unsigned long)pTi->Height << 30) | ((unsigned long)4 << 32));
        }
    } else {
        pTi_head = head_get(this, pFi);
        pTi_head->Pix_num = Pix_num;
        *(unsigned int *)pTi_head = (Kind & 0xffffff) | (Frame << 24);
        pTi = info_get(this, mTex_info_buf, Pix_num);
        Clut_group = -1;
        pTi_head->pTex_info = pTi;
        pTi_up = pTi + Pix_num - 1;
        pTi_down = pTi;
        switch (Alloc_type & 0xf) {
        case 0:
            break;
        case 1:
            pTi_head->pPix_image = (char *)pOh + pPh->Ofs;
            pTi_head->Tex_page_num = pOh->Trans_page;
            break;
        case 2:
            break;
        default:
            break;
        }
        for (; (int)Pix_num > 0; Pix_num--) {
            Page_size = pPh->Size;
            if (Page_size < 8192) {
                al = (Page_size >> 8) - 1;
                al_size = (pFi->Fraction_size + al) & ~al;
                if (pFi->Fraction_size == 0 || al_size + (Page_size >> 8) > 32) {
                    Pix_adr = pFi->Pix_adr;
                    pFi->Pix_adr_s = Pix_adr;
                    pFi->Pix_adr += 32;
                } else {
                    Pix_adr = (pFi->Pix_adr_s + al) & ~al;
                }
                pFi->Fraction_size = (al_size + (Page_size >> 8)) & 0x1f;
            } else {
                Pix_adr = pFi->Pix_adr;
            }
            if (pPh->Mipmap_level) {
                if (!(pTi->Attribute & 4))
                    pTi->Attribute |= 2;
                pTi = pTi_up--;
            } else {
                pTi = pTi_down++;
            }
            pTi->Attribute = 1;
            if (pPh->Mipmap_level)
                pTi->Attribute |= 4;
            pTi->Width = pPh->Width;
            pTi->Height = pPh->Height;
            pTi->Psm = pPh->Depth;
            pTi->Mip_num = 0;
            pTi->Mip_ofs = 0;
            pTi->Pix_adr = Pix_adr;
            pTi->pTi_head = pTi_head;
            pTi->Clut_adr = Clut_adr;
            pTi->Clut_num = Clut_h;
            if (!clut_pack) {
                for (; pPh->Use_clut_group > Clut_group; Clut_group++, pCh++) {
                    classCLUT_MAN *pCm = &mClut_frame[pFi->Cf_no];
                    unsigned int image = (unsigned int)pOh + pCh->Ofs;
                    unsigned int num = pCh->Height;
                    int ofs;

                    Clut_adr = 0;
                    switch (pPh->Depth) {
                    case 20:
                    case 36:
                    case 44:
                        Clut_adr = clut_adr4(pCm->mBase_adr, pCm->mOfs);
                        pCm->mOfs += num;
                        Mapping_oim_clut(image, Clut_adr, num, 0);
                        break;
                    case 19:
                    case 27:
                        ofs = (pCm->mOfs + 3) >> 2;
                        Clut_adr = (unsigned short)clut_adr8(pCm->mBase_adr, ofs);
                        pCm->mOfs = (ofs + num) << 2;
                        Mapping_oim_clut(image, Clut_adr, num, 1);
                        break;
                    }
                    pTi->Clut_adr = Clut_adr;
                    Clut_h = pCh->Height;
                    pTi->Clut_num = Clut_h;
                }
            } else {
                Injection_clut(pTi, pOh);
            }
            switch (Alloc_type & 0xf) {
            case 0:
                load_image(pPh->Width, pPh->Height, (unsigned int)pOh + pPh->Ofs, pTi->Pix_adr, pPh);
                break;
            case 1:
                if (!pOh->Trans_flg)
                    tex_trans_set(pFi, pTi, (unsigned int)pOh + pPh->Ofs);
                break;
            case 2:
                break;
            default:
                break;
            }
            if (pPh->Mipmap_level) {
                pTi_down[-1].Mip_num = pPh->Mipmap_level;
                switch (pPh->Mipmap_level) {
                case 1:
                    pTi_down[-1].Mip_ofs = pTi - pTi_head->pTex_info;
                    pTi->Tex0 = (unsigned long)pTi->Pix_adr | ((long)((1 << pTi->Width) >> 6) << 14);
                    break;
                case 2:
                    pTi->Tex0 = ((unsigned long)pTi->Pix_adr << 20) | ((long)((1 << pTi->Width) >> 6) << 34);
                    break;
                case 3:
                    pTi->Tex0 = ((unsigned long)pTi->Pix_adr << 40) | ((long)((1 << pTi->Width) >> 6) << 54);
                    break;
                }
            } else {
                pTi->Tex0 = (unsigned long)pTi->Pix_adr | ((long)((1 << pTi->Width) >> 6) << 14) | ((unsigned long)pTi->Psm << 20) |
                    ((unsigned long)pTi->Width << 26) | ((unsigned long)pTi->Height << 30) | ((unsigned long)4 << 32) |
                    ((unsigned long)pTi->Clut_adr << 37) | ((unsigned long)0x20000000 << 32);
            }
            Pix_adr += Page_size >> 8;
            if (Page_size < 8192)
                pFi->Pix_adr_s = Pix_adr;
            else
                pFi->Pix_adr = Pix_adr;
            pPh++;
        }
        switch (Alloc_type & 0xf) {
        case 0:
            break;
        case 1:
            if (pOh->Trans_flg)
                tex_trans_set(pFi, pTi_head);
            break;
        case 2:
            break;
        default:
            break;
        }
    }
    return (classTEX_HANDLE *)pTi_head->pTex_info;
}

#endif
