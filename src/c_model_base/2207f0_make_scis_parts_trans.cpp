// Recovered from c_model_base.cpp: make_scis_parts_trans at 0x2207f0, 520 bytes.

#ifndef RECOVERED_MAKE_SCIS_PARTS_TRANS_CPP
#define RECOVERED_MAKE_SCIS_PARTS_TRANS_CPP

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
    unsigned char _pad_60[8];
    DMA_VIF * pTag_semi_head_wb[2]; // +0x68
    unsigned char _pad_70[0x90 - 0x70];
    unsigned char m90[0x10];       // +0x90
    unsigned char _pad_a0[0xc0 - 0xa0];
    unsigned long mc0;             // +0xc0
};

extern unsigned char DAT_004d38f0[];

struct MOD_HEAD {
    unsigned short mParts_num;     // +0x00
    unsigned short mJnt_num;       // +0x02
};

struct MD_SCIS_PARTS_TRANS {
    DMA_VIF Fenv;                  // +0x00
    DMA_VIF Scis;                  // +0x10
    DMA_VIF Gs;                    // +0x20
    unsigned long Giftag[2];       // +0x30
    unsigned long Prim0[2];        // +0x40
    DMA_VIF Gs2;                   // +0x50
    unsigned long Prim1[2];        // +0x60
    DMA_VIF Ft;                    // +0x10
    DMA_VIF Parts;                 // +0x20
    DMA_VIF Micro;                 // +0x30
    DMA_VIF Head;                  // +0x40
};

#define DMA_ADDR(a) ((unsigned long)((unsigned int)(a) & 0xfffffff) << 32)
class classMODEL_BASE {
public:
    unsigned int mAttribute;       // +0x0
    unsigned char _pad_4[0x78 - 4];
    MOD_HEAD * mpMod;              // +0x78
    unsigned char _pad_7c[0x120 - 0x7c];
    classMODEL_BASE * mpParent;    // +0x120
    unsigned char _pad_124[0x154 - 0x124];
    MD_FIRST_TRANS * mpFt;                   // +0x154
    void * mpFenv;                 // +0x158
    unsigned char * make_scis_parts_trans(unsigned int * pBuf, MD_PARTS_WORK * pParts, unsigned int wb_id);
};


unsigned char * classMODEL_BASE::make_scis_parts_trans(unsigned int * pBuf, MD_PARTS_WORK * pParts, unsigned int wb_id)
{
    MD_SCIS_PARTS_TRANS * pSpt;
    MD_FIRST_TRANS * pFt;
    MD_PARTS_WORK * pTmp;

    pSpt = (MD_SCIS_PARTS_TRANS *)pBuf;
    pFt = mpFt;
    pSpt->Fenv.tag = DMA_ADDR(mpFenv) | 0x30000003;
    pSpt->Fenv.vif0 = 0;
    pSpt->Fenv.vif1 = 0x50000003;
    pSpt->Scis.tag = DMA_ADDR(DAT_004d38f0) | 0x30000004;
    pSpt->Scis.vif0 = 0;
    pSpt->Scis.vif1 = 0x6c040102;
    pSpt->Gs.tag = 0x10000002;
    pSpt->Gs.vif0 = 0;
    pSpt->Gs.vif1 = 0x6c020100;
    pSpt->Giftag[0] = 0x3000000000008000;
    pSpt->Giftag[1] = 0x412;
    pSpt->Prim0[0] = (pParts->mc0 & 0x7ff) << 47 | 0x3000400000008000;
    pSpt->Prim0[1] = 0x412;
    pSpt->Gs2.tag = 0x10000001;
    pSpt->Gs2.vif0 = 0;
    pSpt->Gs2.vif1 = 0x6c010106;
    pSpt->Prim1[0] = (pParts->mc0 & 0x7df | 1) << 47 | 0x3000400000008000;
    pSpt->Prim1[1] = 0x412;
    if (!(mAttribute & 0x2000)) {
        pSpt->Ft.tag = DMA_ADDR(pFt->mBody) | ((long)(mpMod->mJnt_num * 4 + 9) | 0x30000000);
    } else {
        pSpt->Ft.tag = DMA_ADDR(((MD_FIRST_TRANS *)(pTmp = (MD_PARTS_WORK *)mpParent->mpFt))->mBody) | ((long)(mpParent->mpMod->mJnt_num * 4 + 9) | 0x30000000);
    }
    pSpt->Ft.vif0 = 0x01000404;
    pSpt->Ft.vif1 = 0x6c0803f8;
    pTmp = pParts;
    pSpt->Parts.tag = DMA_ADDR(pTmp->m90) | 0x30000007;
    pSpt->Parts.vif0 = 0;
    pSpt->Parts.vif1 = 0x50000004;
    pSpt->Micro.tag = pParts->pTag_micro_wb[wb_id]->tag;
    pSpt->Micro.vif0 = 0;
    pSpt->Micro.vif1 = 0;
    pSpt->Head.tag = DMA_ADDR(pParts->pTag_semi_head_wb[wb_id]) | 0x20000000;
    pSpt->Head.vif0 = 0;
    pSpt->Head.vif1 = 0;
    return (unsigned char *)(pSpt + 1);
}

#endif
