// frame_init  0x12ffa0  (188 bytes)  from c_vram.cpp
// classVRAM::frame_init.  Claims a VRAM frame record: scans the ten 0x70-byte
// FRAME_INFO records for the first free one (Be_flg == 0) or the one whose Id
// matches, resets its pixel address from Pix_adr_head, clears the tex-info
// chain tail, detaches any pending _TEX_TRANS_WK list into the VRAM free list,
// and clears the CLUT entry short selected by Cf_no.
//
// The search loop is `while (p->Be_flg && p->Id != Frame) p++;` — the byte
// truth test is the sltu/xori normalisation.  pTex_trans_top must be stored 0
// before the (dead in practice) non-zero test; MWCC does not forward the store.
// The CLUT store must be raw pointer arithmetic from `this`: the array-index
// form `mClut_frame[cf].m2` emits the commuted `addu v1,v1,a0`.

struct _TEX_INFO_HEAD {
    unsigned char Group;
    unsigned char Id;
    unsigned char Type;
    unsigned char Frame_id;
    unsigned short Attribute;
    unsigned short Pix_num;
    void *pPix_image;
    unsigned int Tex_page_num;
    void *pTex_info;
    _TEX_INFO_HEAD *pNext;
};

struct _TEX_TRANS_WK {
    _TEX_TRANS_WK *pNext;
};

struct FRAME_INFO {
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
    char pad[0x70 - 0x38];
};

struct CLUT_MAN {
    short m0;
    short m2;
    char pad[4];
};

class classVRAM {
public:
    FRAME_INFO mFrame_info_buf[10];
    CLUT_MAN mClut_frame[5];
    char pad[0x3a90 - 0x488];
    _TEX_TRANS_WK *mpTex_trans_wk_top;

    void frame_init(unsigned char Frame);
};

void classVRAM::frame_init(unsigned char Frame)
{
    FRAME_INFO *p = mFrame_info_buf;
    while (p->Be_flg && p->Id != Frame) {
        p++;
    }
    p->Pix_adr = p->Pix_adr_head;
    p->Tex_info_head.pNext = 0;
    p->pTex_info_tail = &p->Tex_info_head;
    p->pTex_trans_top = 0;
    p->Fraction_size = 0;
    if (p->pTex_trans_top != 0) {
        _TEX_TRANS_WK *w = p->pTex_trans_top;
        while (w->pNext != 0) {
            w = w->pNext;
        }
        w->pNext = mpTex_trans_wk_top;
        mpTex_trans_wk_top = p->pTex_trans_top;
        p->pTex_trans_top = 0;
    }
    *(short *)((char *)this + (p->Cf_no << 3) + 0x462) = 0;
}
