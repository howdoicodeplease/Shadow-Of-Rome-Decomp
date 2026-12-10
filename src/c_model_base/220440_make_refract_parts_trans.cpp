// Recovered from c_model_base.cpp: make_refract_parts_trans at 0x220440, 932 bytes.
// group2: refraction packet (BITBLTBUF/TEXA/CLAMP), parent-ft reuse of pRefParam

// Recovered from c_model_base.cpp: make_refract_parts_trans at 0x220440, 932 bytes.

#ifndef RECOVERED_MAKE_REFRACT_PARTS_TRANS_CPP
#define RECOVERED_MAKE_REFRACT_PARTS_TRANS_CPP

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

struct MD_EX_REFRACT {
    int mType;                     // +0x00
    MD_EX_REFRACT * mpNext;        // +0x04
    float mRate;                   // +0x08
    int _pad_c;
};

struct MD_PARTS_WORK {
    unsigned char _pad_0[0x20];
    MD_EX_REFRACT * mpEx;          // +0x20
    unsigned char _pad_24[0x30 - 0x24];
    DMA_TAG * pTag_ref_wb[2];      // +0x30
    DMA_VIF * pTag_next_wb[2];     // +0x38
    void * pTag_parts_wb[2];       // +0x40
    DMA_VIF * pTag_group_wb[2];    // +0x48
    DMA_VIF * pTag_micro_wb[2];    // +0x50
    DMA_VIF * pTag_head_wb[2];     // +0x58
    unsigned char _pad_60[0x90 - 0x60];
    unsigned char m90[0x10];       // +0x90
    unsigned char _pad_a0[0xc0 - 0xa0];
    unsigned long mc0;             // +0xc0
};

struct sceGsTex0 {
    unsigned long TBP0:14;
    unsigned long TBW:6;
    unsigned long PSM:6;
    unsigned long TW:4;
    unsigned long TH:4;
    unsigned long TCC:1;
    unsigned long TFX:2;
    unsigned long CBP:14;
    unsigned long CPSM:4;
    unsigned long CSM:1;
    unsigned long CSA:5;
    unsigned long CLD:3;
};

extern sceGsTex0 DAT_004ec4a8;

struct MOD_HEAD {
    unsigned short mParts_num;     // +0x00
    unsigned short mJnt_num;       // +0x02
};

struct MD_REFRACT_PARTS_TRANS {
    DMA_VIF Fenv;                  // +0x00
    DMA_VIF Gs;                    // +0x10
    unsigned long Giftag[2];       // +0x20
    unsigned long Bitbltbuf[2];    // +0x30
    unsigned long Trxpos[2];       // +0x40
    unsigned long Trxreg[2];       // +0x50
    unsigned long Trxdir[2];       // +0x60
    unsigned long Texflush[2];     // +0x70
    unsigned long Texa[2];         // +0x80
    unsigned long Clamp[2];        // +0x90
    DMA_VIF Ref;                   // +0xa0
    float Param[4];                // +0xb0
    DMA_VIF Ft;                    // +0xc0
    DMA_VIF Parts;                 // +0xd0
    DMA_VIF Micro;                 // +0xe0
    DMA_VIF Head;                  // +0xf0
    DMA_VIF Gs2;                   // +0x100
    unsigned long Giftag2[2];      // +0x110
    unsigned long Texa2[2];        // +0x120
    unsigned long Clamp2[2];       // +0x130
    DMA_VIF End;                   // +0x140
};

#define DMA_ADDR(a) ((unsigned long)((unsigned int)(a) & 0xfffffff) << 32)
#define SCE_GS_SET_BITBLTBUF(sbp, sbw, spsm, dbp, dbw, dpsm) \
    ((unsigned long)(sbp) | ((unsigned long)(sbw) << 16) | \
    ((unsigned long)(spsm) << 24) | ((unsigned long)(dbp) << 32) | \
    ((unsigned long)(dbw) << 48) | ((unsigned long)(dpsm) << 56))

class classMODEL_BASE {
public:
    unsigned int mAttribute;       // +0x0
    unsigned char _pad_4[0x78 - 4];
    MOD_HEAD * mpMod;              // +0x78
    unsigned char _pad_7c[0x120 - 0x7c];
    classMODEL_BASE * mpParent;    // +0x120
    unsigned char _pad_124[0x154 - 0x124];
    MD_FIRST_TRANS * mpFt;         // +0x154
    void * mpFenv;                 // +0x158
    unsigned char * make_refract_parts_trans(unsigned int * pBuf, MD_PARTS_WORK * pParts, unsigned int wb_id);
};


unsigned char * classMODEL_BASE::make_refract_parts_trans(unsigned int * pBuf, MD_PARTS_WORK * pParts, unsigned int wb_id)
{
    MD_REFRACT_PARTS_TRANS * pRpt;
    MD_FIRST_TRANS * pFt;
    MD_EX_REFRACT Ref_dummy;
    MD_EX_REFRACT * pRefParam;

    pRpt = (MD_REFRACT_PARTS_TRANS *)pBuf;
    pFt = mpFt;
    for (pRefParam = pParts->mpEx; pRefParam != 0; pRefParam = pRefParam->mpNext) {
        if (pRefParam->mType == 2) break;
    }
    if (pRefParam == 0) {
        pRefParam = &Ref_dummy;
        Ref_dummy.mRate = 0.01f;
    }
    pRpt->Fenv.tag = DMA_ADDR(mpFenv) | 0x30000003;
    pRpt->Fenv.vif0 = 0;
    pRpt->Fenv.vif1 = 0x50000003;
    pRpt->Gs.tag = 0x10000008;
    pRpt->Gs.vif0 = 0;
    pRpt->Gs.vif1 = 0x50000008;
    pRpt->Giftag[0] = 0x1000000000008007;
    pRpt->Giftag[1] = 0xe;
    pRpt->Bitbltbuf[0] = SCE_GS_SET_BITBLTBUF(DAT_004ec4a8.TBP0, DAT_004ec4a8.TBW, DAT_004ec4a8.PSM,
                                              0xf00, DAT_004ec4a8.TBW, DAT_004ec4a8.PSM);
    pRpt->Bitbltbuf[1] = 0x50;
    pRpt->Trxpos[0] = 0;
    pRpt->Trxpos[1] = 0x51;
    pRpt->Trxreg[0] = 0xe000000200;
    pRpt->Trxreg[1] = 0x52;
    pRpt->Trxdir[0] = 2;
    pRpt->Trxdir[1] = 0x53;
    pRpt->Texflush[0] = 0;
    pRpt->Texflush[1] = 0x3f;
    pRpt->Texa[0] = 0x8000000080;
    pRpt->Texa[1] = 0x3b;
    pRpt->Clamp[0] = 0x37c007fc00a;
    pRpt->Clamp[1] = 8;
    pRpt->Ref.tag = 0x10000001;
    pRpt->Ref.vif0 = 0;
    pRpt->Ref.vif1 = 0x6c0103e8;
    pRpt->Param[0] = 1792.0f;
    pRpt->Param[1] = 1936.0f;
    pRpt->Param[2] = pRefParam->mRate;
    pRpt->Param[3] = 0.0f;
    if (!(mAttribute & 0x2000)) {
        pRpt->Ft.tag = DMA_ADDR(pFt->mBody) | ((long)(mpMod->mJnt_num * 4 + 9) | 0x30000000);
    } else {
        pRpt->Ft.tag = DMA_ADDR(((MD_FIRST_TRANS *)(pRefParam = (MD_EX_REFRACT *)mpParent->mpFt))->mBody) | ((long)(mpParent->mpMod->mJnt_num * 4 + 9) | 0x30000000);
    }
    pRpt->Ft.vif0 = 0x01000404;
    pRpt->Ft.vif1 = 0x6c0803f8;
    pParts->mc0 &= 0x71f;
    pRpt->Parts.tag = DMA_ADDR(pParts->m90) | 0x30000007;
    pRpt->Parts.vif0 = 0;
    pRpt->Parts.vif1 = 0x50000004;
    pRpt->Micro.tag = pParts->pTag_micro_wb[wb_id]->tag;
    pRpt->Micro.vif0 = 0;
    pRpt->Micro.vif1 = 0;
    pRpt->Head.tag = DMA_ADDR(pParts->pTag_head_wb[wb_id]) | 0x20000000;
    pRpt->Head.vif0 = 0;
    pRpt->Head.vif1 = 0;
    pRpt->Gs2.tag = 0x10000003;
    pRpt->Gs2.vif0 = 0;
    pRpt->Gs2.vif1 = 0x50000003;
    pRpt->Giftag2[0] = 0x1000000000008002;
    pRpt->Giftag2[1] = 0xe;
    pRpt->Texa2[0] = 0x8000000000;
    pRpt->Texa2[1] = 0x3b;
    pRpt->Clamp2[0] = 0;
    pRpt->Clamp2[1] = 8;
    pRpt->End.tag = 0x70000000;
    pRpt->End.vif0 = 0;
    pRpt->End.vif1 = 0;
    pParts->pTag_next_wb[wb_id][1].tag = DMA_ADDR(&pRpt->Gs2) | 0x20000000;
    return (unsigned char *)(pRpt + 1);
}

#endif
