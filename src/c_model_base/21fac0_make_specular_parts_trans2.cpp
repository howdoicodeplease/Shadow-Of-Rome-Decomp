// Recovered from c_model_base.cpp: make_specular_parts_trans2 at 0x21fac0, 2428 bytes.
// classMODEL_BASE::make_specular_parts_trans2 byte-exact

// Recovered from c_model_base.cpp: classMODEL_BASE::make_specular_parts_trans2 at 0x21fac0, 2428 bytes.
// Same packet family as make_specular_parts_trans3 (0x21eff0), with a texture
// based dummy lightmap and the parts env copied into the packet.

#ifndef RECOVERED_MAKE_SPECULAR_PARTS_TRANS2_CPP
#define RECOVERED_MAKE_SPECULAR_PARTS_TRANS2_CPP

#include "include/vu0.h"

#define Q(p, o) (*(unsigned long *)((char *)(p) + (o)))
#define W(p, o) (*(unsigned int *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))

struct MD_EX_LIGHTMAP {
    int Type;                       // +0x0
    MD_EX_LIGHTMAP *pNext;          // +0x4
    unsigned long Tex0;             // +0x8
    unsigned long Tag;              // +0x10
    unsigned int Col;               // +0x18
    float Rate;                     // +0x1c
} __attribute__((aligned(16)));

struct MD_FIRST_TRANS {
    unsigned char _pad_0[0x20];
    unsigned char Tag[0x40 - 0x20]; // +0x20
    float Col[3];                   // +0x40
    unsigned char _pad_4c[0x68 - 0x4c];
    float Lv0[4];                   // +0x68
    float Lv1[4];                   // +0x78
    float Lv2[4];                   // +0x88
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
    void *mpFenv;                   // +0x158
    unsigned char * make_specular_parts_trans2(unsigned int * pBuf, MD_PARTS_WORK * pParts, MOD_PARTS_TBL * pParts_tbl, unsigned int wb_id, unsigned char clut);
};

struct MAT44 { float m[4][4]; } __attribute__((aligned(16)));
extern MAT44 DAT_004d39b0;
class classTEX_HANDLE;
class classTEX_MAN;
extern classTEX_MAN DAT_004ecd50;
extern "C" classTEX_HANDLE *get_tex_handle(classTEX_MAN *, int, int);
typedef unsigned long u_long128 __attribute__((vector_size(16)));
extern "C" u_long128 get_tex0(classTEX_HANDLE *, int, unsigned int);
struct QENV { __int128 q[4]; };

static inline unsigned int MakeCol(unsigned char r, unsigned char g, unsigned char b) { return r + (g << 8) + (b << 16); }

#define DMA_ADDR(a) ((unsigned long)((unsigned int)(a) & 0xfffffff) << 32)

unsigned char * classMODEL_BASE::make_specular_parts_trans2(unsigned int * pBuf, MD_PARTS_WORK * pParts, MOD_PARTS_TBL * pParts_tbl, unsigned int wb_id, unsigned char clut)
{
    unsigned int * pRpt;
    MD_FIRST_TRANS * pFt;
    MD_EX_LIGHTMAP Lmap_dummy;
    MD_EX_LIGHTMAP * pLmapParam;
    unsigned char sr;
    unsigned char sg;
    unsigned char sb;
    classTEX_HANDLE * pTex;
    sceVu0FVECTOR fHvec;
    sceVu0FVECTOR fLvec;
    sceVu0FVECTOR fTvec;
    MD_OBJ_GROUP_ENV_PLUS * pGenv_p;

    pFt = mpFt;
    pLmapParam = pParts->pEx_work;
    pRpt = pBuf;
    while (pLmapParam) {
        if (pLmapParam->Type == 1) break;
        pLmapParam = pLmapParam->pNext;
    }
    if (pLmapParam == 0) {
        pLmapParam = &Lmap_dummy;
        pTex = get_tex_handle(&DAT_004ecd50, 0, 31);
        Lmap_dummy.Tex0 = get_tex0(pTex, 0, clut) & 0xfffffffbffffffffUL;
        Lmap_dummy.Rate = pParts->Refraction_rate;
        sr = (pParts->Refraction_rgba & 0xff) * pFt->Col[0];
        sg = ((pParts->Refraction_rgba >> 8) & 0xff) * pFt->Col[1];
        sb = ((pParts->Refraction_rgba >> 16) & 0xff) * pFt->Col[2];
        Lmap_dummy.Col = MakeCol(sr, sg, sb);
        if (pParts_tbl) {
            if (!(pParts_tbl->Attr & 0x10000)) {
                if (mFade_alpha && !(mAttribute & 0x80000000) && (pParts->Attribute & 0x3000000) != 0x3000000) {
                    Lmap_dummy.Tag = ((unsigned long)((255 - mFade_alpha) >> 1) << 32) | 0x68;
                } else {
                    Lmap_dummy.Tag = (128UL << 32) | 0x68;
                }
            } else {
                if (mFade_alpha && !(mAttribute & 0x80000000) && (pParts->Attribute & 0x3000000) != 0x3000000) {
                    sr = (float)(Lmap_dummy.Col & 0xff) * (float)mFade_alpha / 255.0f;
                    sg = (float)((Lmap_dummy.Col >> 8) & 0xff) * (float)mFade_alpha / 255.0f;
                    sb = (float)((Lmap_dummy.Col >> 16) & 0xff) * (float)mFade_alpha / 255.0f;
                    Lmap_dummy.Col = MakeCol(sr, sg, sb);
                }
                Lmap_dummy.Tag = 0x58;
            }
        } else {
            Lmap_dummy.Tag = (128UL << 32) | 0x68;
        }
    }

    Q(pRpt, 0) = DMA_ADDR(mpFenv) | 0x30000003;
    W(pRpt, 8) = 0x11000000;
    W(pRpt, 12) = 0x50000003;
    Q(pRpt, 16) = 0x10000003;
    W(pRpt, 24) = 0;
    W(pRpt, 28) = 0x50000003;
    Q(pRpt, 32) = (0x10000000UL << 32) | 0x8002;
    Q(pRpt, 40) = 14;
    Q(pRpt, 48) = (128UL << 32) | 128;
    Q(pRpt, 56) = 59;
    Q(pRpt, 64) = 5;
    Q(pRpt, 72) = 8;
    Q(pRpt, 80) = 0x10000006;
    W(pRpt, 88) = 0x01000404;
    W(pRpt, 92) = 0x6c0603e8;
    sceVu0CopyMatrix((float (*)[4])((char *)pRpt + 96), DAT_004d39b0.m);
    Q(pRpt, 160) = (0x10000000UL << 32) | 0x8001;
    Q(pRpt, 168) = 14;
    Q(pRpt, 176) = pLmapParam->Tex0;
    Q(pRpt, 184) = 6;
    F(pRpt, 172) = pLmapParam->Rate;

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
    sceVu0Normalize((float *)((char *)pRpt + 144), fHvec);

    if (!(mAttribute & 0x2000)) {
        Q(pRpt, 192) = DMA_ADDR(&pFt->Tag) | ((long)(mpMod->Size * 4 + 9) | 0x30000000);
    } else {
        Q(pRpt, 192) = DMA_ADDR(&((MD_FIRST_TRANS *)(pGenv_p = (MD_OBJ_GROUP_ENV_PLUS *)mpOya_model->mpFt))->Tag) | ((long)(mpOya_model->mpMod->Size * 4 + 9) | 0x30000000);
    }
    W(pRpt, 200) = 0x01000404;
    W(pRpt, 204) = 0x6c0803f8;
    Q(pRpt, 208) = 0x10000000;
    W(pRpt, 216) = 0x6e0143e7;
    if (pParts->Attribute & 1) {
        W(pRpt, 220) = (pLmapParam->Col & 0xffffff) | (pParts->Parts_env.Alpha.FIX << 24);
    } else {
        W(pRpt, 220) = (pLmapParam->Col & 0xffffff) | (pParts->alpha << 24);
    }
    Q(pRpt, 224) = 0x10000004;
    W(pRpt, 232) = 0;
    W(pRpt, 236) = 0x50000004;
    ((QENV *)((char *)pRpt + 240))->q[0] = ((QENV *)&pParts->Parts_env)->q[0];
    ((QENV *)((char *)pRpt + 240))->q[1] = ((QENV *)&pParts->Parts_env)->q[1];
    ((QENV *)((char *)pRpt + 240))->q[2] = ((QENV *)&pParts->Parts_env)->q[2];
    ((QENV *)((char *)pRpt + 240))->q[3] = ((QENV *)&pParts->Parts_env)->q[3];
    Q(pRpt, 272) = pLmapParam->Tag;
    W(pRpt, 288) &= ~0x20;
    W(pRpt, 288) |= 0x40;
    Q(pRpt, 304) = *pParts->pTag_micro_wb[wb_id];
    W(pRpt, 312) = 0;
    W(pRpt, 316) = 0;
    Q(pRpt, 320) = DMA_ADDR(pParts->pTag_head_wb[wb_id]) | 0x20000000;
    W(pRpt, 328) = 0;
    W(pRpt, 332) = 0;
    Q(pRpt, 336) = 0x10000003;
    W(pRpt, 344) = 0x11000000;
    W(pRpt, 348) = 0x50000003;
    Q(pRpt, 352) = (0x10000000UL << 32) | 0x8002;
    Q(pRpt, 360) = 14;
    Q(pRpt, 368) = 128UL << 32;
    Q(pRpt, 376) = 59;
    Q(pRpt, 384) = 0;
    Q(pRpt, 392) = 8;
    Q(pRpt, 400) = 0x70000000;
    W(pRpt, 408) = 0;
    W(pRpt, 412) = 0;
    Q(pParts->pTag_next_wb[wb_id], 16) = DMA_ADDR((char *)pRpt + 336) | 0x20000000;
    return (unsigned char *)pRpt + 416;
}

#endif
