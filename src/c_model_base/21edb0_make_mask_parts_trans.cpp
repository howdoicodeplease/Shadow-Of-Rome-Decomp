// Recovered from c_model_base.cpp: make_mask_parts_trans at 0x21edb0, 564 bytes.
// make_mask_parts_trans

#ifndef RECOVERED_MAKE_MASK_PARTS_TRANS_CPP
#define RECOVERED_MAKE_MASK_PARTS_TRANS_CPP

// Recovered from c_model_base.cpp: classMODEL_BASE::make_mask_parts_trans
// at 0x21edb0, 564 bytes. Builds the DMA packet for a masked part in pBuf:
// a reference to the model's frame environment, the model mask matrix, a
// reference to the first transfer (sized by the joint count), the part's
// data, a copy of the part's micro code tag, a jump to the part's head, a
// unit matrix, and an end tag. The part's next tag for this buffer is set
// to jump to the unit matrix. Returns the end of the packet.

#include "include/vu0.h"

struct DMA_TAG {
    unsigned long tag;
};

struct DMA_VIF {
    unsigned long tag;
    unsigned int vif0;
    unsigned int vif1;
};

struct MD_FIRST_TRANS {
    unsigned char _pad_0[0x20];
    unsigned char mBody[0x10];     // +0x20
};

struct MD_PARTS_WORK {
    unsigned char _pad_0[0x30];
    DMA_TAG * pTag_ref_wb[2];      // +0x30
    DMA_VIF * pTag_next_wb[2];     // +0x38
    void * pTag_parts_wb[2];       // +0x40
    DMA_VIF * pTag_group_wb[2];    // +0x48
    DMA_VIF * pTag_micro_wb[2];    // +0x50
    DMA_VIF * pTag_head_wb[2];     // +0x58
    unsigned char _pad_60[0x90 - 0x60];
    unsigned char m90[0x10];       // +0x90
};

struct MOD_HEAD {
    unsigned short mParts_num;     // +0x00
    unsigned short mJnt_num;       // +0x02
};

struct MD_MASK_PARTS_TRANS {
    DMA_VIF Fenv;                  // +0x00
    DMA_VIF Mask_tag;              // +0x10
    float Mask[4][4];              // +0x20
    DMA_VIF Ft;                    // +0x60
    DMA_VIF Parts;                 // +0x70
    DMA_VIF Micro;                 // +0x80
    DMA_VIF Head;                  // +0x90
    DMA_VIF Unit_tag;              // +0xa0
    float Unit[4][4];              // +0xb0
    DMA_VIF End;                   // +0xf0
};

class classMODEL_BASE {
public:
    unsigned char _pad_0[0x78];
    MOD_HEAD * mpMod;              // +0x78
    unsigned char _pad_7c[0xa0 - 0x7c];
    float mModelMask[4][4];        // +0xa0
    unsigned char _pad_e0[0x154 - 0xe0];
    void * mpFt;                   // +0x154
    void * mpFenv;                 // +0x158
    unsigned char * make_mask_parts_trans(unsigned int * pBuf, MD_PARTS_WORK * pParts, unsigned int wb_id);
};

extern float DAT_004d38b0[4][4] __attribute__((section(".data")));

// A DMA tag's address field (bits 32-59).
#define DMA_ADDR(a) ((unsigned long)((unsigned int)(a) & 0xfffffff) << 32)

unsigned char * classMODEL_BASE::make_mask_parts_trans(unsigned int * pBuf, MD_PARTS_WORK * pParts, unsigned int wb_id)
{
    MD_MASK_PARTS_TRANS * pRpt;
    MD_FIRST_TRANS * pFt;

    pRpt = (MD_MASK_PARTS_TRANS *)pBuf;
    pFt = (MD_FIRST_TRANS *)mpFt;
    pRpt->Fenv.tag = DMA_ADDR(mpFenv) | 0x30000003;
    pRpt->Fenv.vif0 = 0;
    pRpt->Fenv.vif1 = 0x50000003;
    pRpt->Mask_tag.tag = 0x10000004;
    pRpt->Mask_tag.vif0 = 0x01000404;
    pRpt->Mask_tag.vif1 = 0x6c040284;
    sceVu0CopyMatrix(pRpt->Mask, mModelMask);
    pRpt->Ft.tag = DMA_ADDR(pFt->mBody) | ((long)(mpMod->mJnt_num * 4 + 9) | 0x30000000);
    pRpt->Ft.vif0 = 0x01000404;
    pRpt->Ft.vif1 = 0x6c0803f8;
    pRpt->Parts.tag = DMA_ADDR(pParts->m90) | 0x30000007;
    pRpt->Parts.vif0 = 0;
    pRpt->Parts.vif1 = 0x50000004;
    pRpt->Micro.tag = pParts->pTag_micro_wb[wb_id]->tag;
    pRpt->Micro.vif0 = 0;
    pRpt->Micro.vif1 = 0;
    pRpt->Head.tag = DMA_ADDR(pParts->pTag_head_wb[wb_id]) | 0x20000000;
    pRpt->Head.vif0 = 0;
    pRpt->Head.vif1 = 0;
    pRpt->Unit_tag.tag = 0x10000004;
    pRpt->Unit_tag.vif0 = 0x01000404;
    pRpt->Unit_tag.vif1 = 0x6c040284;
    sceVu0CopyMatrix(pRpt->Unit, DAT_004d38b0);
    pRpt->End.tag = 0x70000000;
    pRpt->End.vif0 = 0;
    pRpt->End.vif1 = 0;
    pParts->pTag_next_wb[wb_id][1].tag = DMA_ADDR(&pRpt->Unit_tag) | 0x20000000;
    return (unsigned char *)(pRpt + 1);
}

#endif
