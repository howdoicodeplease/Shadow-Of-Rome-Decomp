// Recovered from c_vram.cpp: init at 0x1300f0, 596 bytes.
// classVRAM::init: exact with 3.0b50 (unrolled loop strength reduction)

#ifndef RECOVERED_INIT_CPP
#define RECOVERED_INIT_CPP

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
    void init();
};


struct DBUFF {
    unsigned char disp[0x50];
    unsigned char giftag0[0xf0];
    unsigned char giftag1[0xf0];
};

extern "C" {
int FUN_00100e98(void *, int, int, int, int, int, int);
int FlushCache(int);
int FUN_00101130(int);
int FUN_00100db0(void *);
int FUN_001011c8(int, int);
}

void classVRAM::init()
{
    DBUFF db;
    unsigned int i;

    FUN_00100e98(&db, 0, 512, 224, 2, 49, 1);
    FlushCache(0);
    FUN_00101130(0);
    FUN_00100db0(db.giftag0);
    FUN_001011c8(0, 0);
    FUN_00100db0(db.giftag1);
    FUN_001011c8(0, 0);
    for (i = 0; i < 10; i++)
        mFrame_info_buf[i].Be_flg = 0;
    for (i = 0; i < 128; i++)
        mTex_info_head_buf[i].Attribute = 0;
    for (i = 0; i < 128; i++)
        mTex_info_buf[i].Attribute = 0;
    for (i = 0; i < 47; i++)
        mTex_trans_wk[i].pNext = &mTex_trans_wk[i + 1];
    mTex_trans_wk[i].pNext = 0;
    mpTex_trans_wk_top = mTex_trans_wk;
}

#endif
