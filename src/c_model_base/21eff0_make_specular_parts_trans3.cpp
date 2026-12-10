// Recovered from c_model_base.cpp: make_specular_parts_trans3 at 0x21eff0, 2756 bytes.
// classMODEL_BASE::make_specular_parts_trans3 byte-exact

// Recovered from c_model_base.cpp: classMODEL_BASE::make_specular_parts_trans3 at 0x21eff0, 2756 bytes.
// Builds the specular (lightmap) parts packet: light colour (from the
// lightmap ex-work, or a dummy built from the parts refraction colour),
// GS register setup, half vector, micro code tag and per-group env copies.

#ifndef RECOVERED_MAKE_SPECULAR_PARTS_TRANS3_CPP
#define RECOVERED_MAKE_SPECULAR_PARTS_TRANS3_CPP

#include "include/vu0.h"

#define Q(p, o) (*(unsigned long *)((char *)(p) + (o)))
#define W(p, o) (*(unsigned int *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))

struct MD_EX_LIGHTMAP {
    int Type;                       // +0x0
    MD_EX_LIGHTMAP *pNext;          // +0x4
    unsigned int _pad_8[2];
    unsigned long Tag;              // +0x10
    unsigned int Col;               // +0x18
    float Rate;                     // +0x1c
} __attribute__((aligned(16)));

struct MD_FIRST_TRANS {
    unsigned char _pad_0[0x20];
    float Col[3];                   // +0x20
    unsigned char _pad_2c[0x60 - 0x2c];
    float Lv0[4];                   // +0x60
    float Lv1[4];                   // +0x70
    float Lv2[4];                   // +0x80
};

struct MOD_PARTS_TBL {
    unsigned char _pad_0[0x1c];
    unsigned int Attr;              // +0x1c
};

struct MD_OBJ_GROUP_ENV {
    unsigned char _pad_0[16];
    unsigned long Tex0;             // +0x10
    unsigned char _pad_18[48 - 24];
};

struct MD_OBJ_GROUP_ENV_PLUS {
    unsigned char _pad_0[48];
    unsigned long Tex0;             // +0x30
    unsigned long _pad_38;
    unsigned long Test;             // +0x40
    unsigned long _pad_48;
    unsigned long Alpha;            // +0x50
    unsigned long _pad_58;
    unsigned long Prim;             // +0x60
    unsigned char _pad_68[0xc0 - 0x68];
    unsigned long Tex1;             // +0xc0
    unsigned long _pad_c8;
    unsigned long Prim2;            // +0xd0
    unsigned long _pad_d8;
};

struct MD_PARTS_ENV {
    unsigned long Gif_tag[2];       // +0x0
    unsigned long Test[2];          // +0x10
    struct { unsigned int A:2, B:2, C:2, D:2, pad:24; unsigned int FIX:8, pad2:24; unsigned long hi; } Alpha; // +0x20
    unsigned long Prim[2];          // +0x30
};

struct MD_PARTS_WORK {
    unsigned char Be_flg;           // +0x0
    unsigned char Group_num;        // +0x1
    unsigned char Vu_type;          // +0x2
    unsigned char Mime_flag;        // +0x3
    unsigned int Attribute;         // +0x4
    void *pParts_env;               // +0x8
    MD_OBJ_GROUP_ENV **ppGroup_env_tbl; // +0xc
    void *pCloth_wk;                // +0x10
    void *ppGroup_tbl;              // +0x14
    float Refraction_rate;          // +0x18
    unsigned int Refraction_rgba;   // +0x1c
    MD_EX_LIGHTMAP *pEx_work;       // +0x20
    MD_OBJ_GROUP_ENV_PLUS **(ppGroup_env_p_tbl[2]); // +0x24
    unsigned int _pad;              // +0x2c
    void *pTag_ref_wb[2];           // +0x30
    void *pTag_next_wb[2];          // +0x38
    void *pTag_parts_wb[2];         // +0x40
    void *pTag_group_wb[2];         // +0x48
    unsigned long *pTag_micro_wb[2]; // +0x50
    void *pTag_head_wb[2];          // +0x58
    void *pTag_bump_wb[2];          // +0x60
    void *pTag_call_wb[2];          // +0x68
    unsigned char _pad_70[0x90 - 0x70];
    MD_PARTS_ENV Parts_env;         // +0x90
    unsigned char _pad_d0[0xe0 - 0xd0];
    unsigned int alpha;             // +0xe0
};

struct MOD_HEAD {
    unsigned short _pad_0;
    unsigned short Size;            // +0x2
};

class classMODEL_BASE {
public:
    unsigned int mAttribute;        // +0x0
    unsigned char _pad_4[0x78 - 4];
    MOD_HEAD *mpMod;                // +0x78
    unsigned char _pad_7c[0x120 - 0x7c];
    classMODEL_BASE *mpOya_model;   // +0x120
    unsigned char _pad_124[0x130 - 0x124];
    unsigned char mFade_alpha;      // +0x130
    unsigned char mDisp_status;     // +0x131
    unsigned char _pad_132[0x154 - 0x132];
    MD_FIRST_TRANS *mpFt;           // +0x154
    unsigned char * make_specular_parts_trans3(unsigned int * pBuf, MD_PARTS_WORK * pParts, MOD_PARTS_TBL * pParts_tbl, unsigned int wb_id);
};

struct MAT44 { float m[4][4]; } __attribute__((aligned(16)));
extern MAT44 DAT_004d39b0;
extern MAT44 DAT_004d38f0;

static inline unsigned int MakeCol(unsigned char r, unsigned char g, unsigned char b) { return r + (g << 8) + (b << 16); }

#define DMA_ADDR(a) ((unsigned long)((unsigned int)(a) & 0xfffffff) << 32)

unsigned char * classMODEL_BASE::make_specular_parts_trans3(unsigned int * pBuf, MD_PARTS_WORK * pParts, MOD_PARTS_TBL * pParts_tbl, unsigned int wb_id)
{
    unsigned int * pRpt;
    MD_FIRST_TRANS * pFt;
    MD_EX_LIGHTMAP Lmap_dummy;
    MD_EX_LIGHTMAP * pLmapParam;
    unsigned char sr;
    unsigned char sg;
    unsigned char sb;
    sceVu0FVECTOR fHvec;
    sceVu0FVECTOR fLvec;
    sceVu0FVECTOR fTvec;
    MD_OBJ_GROUP_ENV_PLUS * pGenv_p;
    MD_OBJ_GROUP_ENV * pGenv;
    MD_PARTS_ENV * pPenv;
    unsigned int i;

    pLmapParam = pParts->pEx_work;
    pRpt = pBuf;
    pFt = mpFt;
    while (pLmapParam) {
        if (pLmapParam->Type == 1) break;
        pLmapParam = pLmapParam->pNext;
    }
    if (pLmapParam == 0) {
        pLmapParam = &Lmap_dummy;
        Lmap_dummy.Rate = pParts->Refraction_rate;
        sr = (pParts->Refraction_rgba & 0xff) * pFt->Col[0];
        sg = ((pParts->Refraction_rgba >> 8) & 0xff) * pFt->Col[1];
        sb = ((pParts->Refraction_rgba >> 16) & 0xff) * pFt->Col[2];
        Lmap_dummy.Col = MakeCol(sr, sg, sb);
        if (!(pParts_tbl->Attr & 0x10000)) {
            if (mDisp_status == 3) {
                Lmap_dummy.Tag = ((unsigned long)((255 - mFade_alpha) >> 1) << 32) | 0x68;
            } else if (mAttribute & 0x80000000) {
                Lmap_dummy.Tag = (96UL << 32) | 0x68;
            } else {
                Lmap_dummy.Tag = (128UL << 32) | 0x68;
            }
        } else {
            if (mDisp_status == 3) {
                sr = (float)(Lmap_dummy.Col & 0xff) * (float)mFade_alpha / 255.0f;
                sg = (float)((Lmap_dummy.Col >> 8) & 0xff) * (float)mFade_alpha / 255.0f;
                sb = (float)((Lmap_dummy.Col >> 16) & 0xff) * (float)mFade_alpha / 255.0f;
                Lmap_dummy.Col = MakeCol(sr, sg, sb);
            } else if (mAttribute & 0x80000000) {
                sr = 0.75f * (Lmap_dummy.Col & 0xff);
                sg = 0.75f * ((Lmap_dummy.Col >> 8) & 0xff);
                sb = 0.75f * ((Lmap_dummy.Col >> 16) & 0xff);
                Lmap_dummy.Col = MakeCol(sr, sg, sb);
            }
            Lmap_dummy.Tag = 0x58;
        }
    }

    Q(pRpt, 0) = DMA_ADDR(&pParts->Parts_env) | 0x30000007;
    W(pRpt, 8) = 0x10000000;
    W(pRpt, 12) = 0x50000004;
    if (!(mAttribute & 0x2000)) {
        Q(pRpt, 16) = DMA_ADDR(&pFt->Col) | ((long)(mpMod->Size * 4 + 9) | 0x30000000);
    } else {
        // The pGenv_p assignment only fixes evaluation order (retail loads
        // the oya mpFt before mpMod); pGenv_p is set again before its use.
        Q(pRpt, 16) = DMA_ADDR(&((MD_FIRST_TRANS *)(pGenv_p = (MD_OBJ_GROUP_ENV_PLUS *)mpOya_model->mpFt))->Col) | ((long)(mpOya_model->mpMod->Size * 4 + 9) | 0x30000000);
    }
    W(pRpt, 24) = 0x01000404;
    W(pRpt, 28) = 0x6c0803f8;
    Q(pRpt, 32) = 0x10000006;
    W(pRpt, 40) = 0;
    W(pRpt, 44) = 0x6e0143e7;
    if (pParts->Attribute & 1) {
        W(pRpt, 48) = (pLmapParam->Col & 0xffffff) | (pParts->Parts_env.Alpha.FIX << 24);
    } else {
        W(pRpt, 48) = (pLmapParam->Col & 0xffffff) | (pParts->alpha << 24);
    }
    W(pRpt, 52) = 0;
    W(pRpt, 56) = 0;
    W(pRpt, 60) = 0x6c0503e8;
    sceVu0CopyMatrix((float (*)[4])((char *)pRpt + 64), DAT_004d39b0.m);
    W(pRpt, 128) = 0;
    W(pRpt, 132) = 0;
    W(pRpt, 136) = 0;
    F(pRpt, 140) = pLmapParam->Rate;

    fLvec[0] = pFt->Lv0[0];
    fLvec[1] = pFt->Lv1[0];
    fLvec[2] = pFt->Lv2[0];
    sceVu0Normalize(fLvec, fLvec);
    fLvec[3] = 0.0f;
    fHvec[0] = 0.0f;
    fHvec[1] = 0.0f;
    fHvec[2] = -1.0f;
    fHvec[3] = 0.0f;
    sceVu0ApplyMatrix(fTvec, DAT_004d39b0.m, fLvec);
    sceVu0AddVector(fHvec, fHvec, fTvec);
    sceVu0Normalize((float *)((char *)pRpt + 112), fHvec);

    Q(pRpt, 144) = 0x10000007;
    W(pRpt, 152) = 0;
    W(pRpt, 156) = 0x6c070100;
    Q(pRpt, 160) = (0x30000000UL << 32) | 0x8000;
    Q(pRpt, 168) = 0x412;
    Q(pRpt, 176) = (0x30000000UL << 32) | 0x8000;
    Q(pRpt, 184) = 0x412;
    sceVu0CopyMatrix((float (*)[4])((char *)pRpt + 192), DAT_004d38f0.m);
    Q(pRpt, 256) = 0x30000000UL << 32;
    Q(pRpt, 264) = 0x412;
    Q(pRpt, 272) = *pParts->pTag_micro_wb[wb_id];
    W(pRpt, 280) = 0;
    W(pRpt, 284) = 0;
    Q(pRpt, 288) = 0x10000003;
    W(pRpt, 296) = 0x11000000;
    W(pRpt, 300) = 0x50000003;
    Q(pRpt, 304) = (0x10000000UL << 32) | 0x8002;
    Q(pRpt, 312) = 14;
    Q(pRpt, 320) = 128UL << 32;
    Q(pRpt, 328) = 59;
    Q(pRpt, 336) = 0;
    Q(pRpt, 344) = 8;
    Q(pRpt, 352) = DMA_ADDR(pParts->pTag_call_wb[wb_id]) | 0x20000000;
    W(pRpt, 360) = 0;
    W(pRpt, 364) = 0;

    pPenv = &pParts->Parts_env;
    pGenv_p = *pParts->ppGroup_env_p_tbl[wb_id];
    pGenv = *pParts->ppGroup_env_tbl;
    for (i = 0; i < pParts->Group_num; i++) {
        pGenv_p->Tex0 = pGenv->Tex0;
        pGenv++;
        pGenv_p->Test = pPenv->Test[0];
        pGenv_p->Alpha = *(unsigned long *)&pPenv->Alpha;
        pGenv_p->Prim = pPenv->Prim[0];
        pGenv_p->Tex1 = pLmapParam->Tag;
        pGenv_p->Prim2 = pPenv->Prim[0] | 0x40;
        pGenv_p++;
    }
    return (unsigned char *)pRpt + 368;
}

#endif
