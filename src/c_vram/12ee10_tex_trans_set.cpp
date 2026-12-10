// Recovered from c_vram.cpp: tex_trans_set at 0x12ee10, 548 bytes.
// exact; DWARF classVRAM layout, DMA_ADDR macro

#ifndef RECOVERED_TEX_TRANS_SET_CPP
#define RECOVERED_TEX_TRANS_SET_CPP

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
    _TEX_TRANS_WK *tex_trans_wk_get(unsigned int);
};


extern "C" {
int FUN_001014e0(void *, short, short, short, short, short, short, short);
int FlushCache(int);
}

#define DMA_ADDR(a) ((unsigned long)((unsigned int)(a) & 0xfffffff) << 32)

unsigned int classVRAM::tex_trans_set(FRAME_INFO *pFi, _TEX_INFO_HEAD *pTi_head)
{
    _TEX_TRANS_WK *pTtrwk;
    _TEX_TRANS_WK *pTtrwk_top;
    unsigned int v_adrs;
    unsigned char *pPixcel;
    unsigned int nPage;
    unsigned int n;
    unsigned int kind;

    nPage = pTi_head->Tex_page_num;
    pPixcel = (unsigned char *)pTi_head->pPix_image;
    v_adrs = pTi_head->pTex_info->Pix_adr;
    if (!(pTtrwk = tex_trans_wk_get((nPage + 62) / 63)))
        return 0;
    kind = pTi_head->Group + ((pTi_head->Type << 16) + (pTi_head->Id << 8));
    for (pTtrwk_top = pTtrwk; pTtrwk_top; pTtrwk_top = pTtrwk_top->pNext)
        pTtrwk_top->kind = kind;
    pTtrwk_top = pTtrwk;
    for (;;) {
        if (nPage > 63)
            n = 63;
        else
            n = nPage;
        pTtrwk->dma_cmd.I64[0] = 0x10000006;
        pTtrwk->dma_cmd.I64[1] = 0;
        FUN_001014e0(&pTtrwk->loadimage, v_adrs, 1, 0, 0, 0, 64, n * 32);
        pTtrwk->dma_ref.I64[0] = DMA_ADDR(pPixcel) | ((unsigned long)((n * 8192) >> 4) | 0x30000000);
        pTtrwk->dma_ref.I64[1] = 0;
        if (!pTtrwk->pNext)
            break;
        pTtrwk->dma_next.I64[0] = DMA_ADDR(&pTtrwk->pNext->dma_cmd) | 0x20000000;
        v_adrs += n * 32;
        pPixcel += n * 8192;
        pTtrwk->dma_next.I64[1] = 0;
        pTtrwk = pTtrwk->pNext;
        nPage -= n;
    }
    pTtrwk->pNext = pFi->pTex_trans_top;
    pFi->pTex_trans_top = pTtrwk_top;
    if (!pTtrwk->pNext) {
        pTtrwk->dma_next.I64[0] = 0x78000000;
        pTtrwk->dma_next.I64[1] = 0;
    } else {
        pTtrwk->dma_next.I64[0] = DMA_ADDR(&pTtrwk->pNext->dma_cmd) | 0x20000000;
        pTtrwk->dma_next.I64[1] = 0;
    }
    FlushCache(0);
    return 1;
}

#endif
