// frame_free  0x12feb0  (236 bytes)  from c_vram.cpp
// classVRAM::frame_free.  Finds the FRAME_INFO record for Frame (same
// `while (Be_flg && Id != Frame) p++;` scan as frame_init), releases its
// TEX_INFO chain and pushes its _TEX_TRANS_WK list onto the VRAM free list,
// then clears the CLUT entry short selected by Cf_no.
//
// The p->Tex_info_head.pNext = 0 store must be written *before* the null
// test on the saved head.  That lets the scheduler put the store in the
// `beqz` delay slot at 0x12fef8; keeping it inside the if leaves a nop in the
// slot and is two words off.  The inner clear loop is `do { ... } while
// (--Pix_num > 0)` (MWCC emits retail's `bgtz`); `!= 0` gives `bne`.  All the
// tex-chain locals are declared before the frame pointer so MWCC keeps the
// frame pointer in a2 and the head in a3 like retail.

struct TEX_INFO {
    char pad10[0x10];
    unsigned char m10;
    char pad[24 - 0x11];
};

struct _TEX_INFO_HEAD {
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

    void frame_free(unsigned char Frame);
};

void classVRAM::frame_free(unsigned char Frame)
{
    _TEX_INFO_HEAD *pTi_head;
    _TEX_INFO_HEAD *pTi_head_start;
    TEX_INFO *pTex_info;
    unsigned short Pix_num;
    FRAME_INFO *p = mFrame_info_buf;
    while (p->Be_flg && p->Id != Frame) {
        p++;
    }
    if (p != 0) {
        pTi_head = p->Tex_info_head.pNext;
        p->Tex_info_head.pNext = 0;
        while (pTi_head != 0) {
            Pix_num = pTi_head->Pix_num;
            pTex_info = pTi_head->pTex_info;
            pTi_head->Attribute = 0;
            do {
                pTex_info->m10 = 0;
                pTex_info++;
            } while (--Pix_num > 0);
            pTi_head = pTi_head->pNext;
        }
        if (p->pTex_trans_top != 0) {
            _TEX_TRANS_WK *w = p->pTex_trans_top;
            while (w->pNext != 0) {
                w = w->pNext;
            }
            w->pNext = mpTex_trans_wk_top;
            mpTex_trans_wk_top = p->pTex_trans_top;
            p->pTex_trans_top = 0;
        }
    }
    *(short *)((char *)this + (p->Cf_no << 3) + 0x462) = 0;
}
