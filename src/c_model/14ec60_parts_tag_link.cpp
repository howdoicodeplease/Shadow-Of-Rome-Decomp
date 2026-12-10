// Recovered from c_model.cpp: parts_tag_link at 0x14ec60, 2332 bytes.
// classMODEL::parts_tag_link byte-exact

// Recovered from c_model.cpp: classMODEL::parts_tag_link at 0x14ec60, 2332 bytes.

#ifndef RECOVERED_PARTS_TAG_LINK_CPP
#define RECOVERED_PARTS_TAG_LINK_CPP

#include "include/vu0.h"

class classMD_SYS;

class classSYSTEM {
public:
    unsigned char _pad_0[0xa];
    unsigned char mWb_id;           // +0xa
};

struct QWORD { unsigned long I64[2]; } __attribute__((aligned(16)));

struct DMA_TAG {
    unsigned int head;              // +0x0
    unsigned int addr;              // +0x4
    unsigned int pad[2];
};

struct MOD_PARTS_TBL { unsigned char _pad[80]; };

struct MOD_HEAD {
    unsigned char _pad_0[16];
    MOD_PARTS_TBL Parts_tbl[1];     // +0x10
};

struct MD_PARTS_WORK {
    unsigned char Be_flg;           // +0x0
    unsigned char Group_num;        // +0x1
    unsigned char Vu_type;          // +0x2
    unsigned char Mime_flag;        // +0x3
    unsigned int Attribute;         // +0x4
    unsigned char _pad_8[0x30 - 8];
    DMA_TAG *pTag_ref_wb[2];        // +0x30
    DMA_TAG *pTag_next_wb[2];       // +0x38
    DMA_TAG *pTag_parts_wb[2];      // +0x40
    DMA_TAG *pTag_group_wb[2];      // +0x48
    DMA_TAG *pTag_micro_wb[2];      // +0x50
    DMA_TAG *pTag_head_wb[2];       // +0x58
    unsigned char _pad_60[0x180 - 0x60];
};

class classMODEL_BASE {
public:
    unsigned int mAttribute;        // +0x0
    unsigned int mAttribute_old;    // +0x4
    unsigned char _pad_8[0x68 - 8];
    unsigned short mParts_num;      // +0x68
    unsigned char _pad_6a[0x78 - 0x6a];
    MOD_HEAD *mpMod;                // +0x78
    MD_PARTS_WORK *mpParts;         // +0x7c
    unsigned char _pad_80[4];
    float mCenter_r;                // +0x84
    float (*mpCenter)[4];           // +0x88
    unsigned char _pad_8c[0x120 - 0x8c];
    classMODEL_BASE *mpOya_model;   // +0x120
    unsigned char _pad_124[0x14c - 0x124];
    QWORD *mpTag_end;               // +0x14c
    unsigned char _pad_150[0x1a0 - 0x150];
    unsigned long **mppMicro;       // +0x1a0
};

class classMODEL : public classMODEL_BASE {
public:
    void parts_tag_link(void);
};

extern float DAT_004d38b0[4][4];
extern classSYSTEM DAT_004ea140;
extern classMD_SYS DAT_004d3b70;
extern float DAT_004d3ab0[4][4];

extern "C" int Vu0_rot_trans_pers_NClip_Zofs(int *, float *, float (*)[4], unsigned int, int);
extern "C" void get_culling_shpere(classMODEL_BASE *, float *, unsigned int);
extern "C" void * packet_malloc(classSYSTEM *, unsigned int);
extern "C" unsigned char * make_semi_parts_trans(classMODEL_BASE *, unsigned int *, MD_PARTS_WORK *, unsigned int);
extern "C" void ot_semi_entry(classMD_SYS *, unsigned int *, unsigned int *, unsigned int, unsigned int);
extern "C" unsigned char * make_mask_parts_trans(classMODEL_BASE *, unsigned int *, MD_PARTS_WORK *, unsigned int);
extern "C" unsigned char * make_specular_parts_trans2(classMODEL_BASE *, unsigned int *, MD_PARTS_WORK *, MOD_PARTS_TBL *, unsigned int, unsigned char);
extern "C" unsigned char * make_specular_parts_trans3(classMODEL_BASE *, unsigned int *, MD_PARTS_WORK *, MOD_PARTS_TBL *, unsigned int);
extern "C" unsigned char * make_refract_parts_trans(classMODEL_BASE *, unsigned int *, MD_PARTS_WORK *, unsigned int);
extern "C" void ot_semi_entry_prim(classMD_SYS *, unsigned int *, unsigned int *, unsigned int);
extern "C" unsigned char * make_scis_parts_trans(classMODEL_BASE *, unsigned int *, MD_PARTS_WORK *, unsigned int);

#define DMA_ADDR_TAG(a, id) (((unsigned long)((unsigned int)(a) & 0xfffffff) << 32) | (id))

void classMODEL::parts_tag_link(void)
{
    int wb_id;
    DMA_TAG * pTag;
    unsigned int * pMem;
    bool clip;
    sceVu0IVECTOR cv;
    float (*pPos)[4];
    unsigned int depth;
    unsigned int i;
    bool flg;
    int parts_no;
    MD_PARTS_WORK * pParts;
    MOD_PARTS_TBL * pParts_tbl;
    unsigned int attr;
    sceVu0FVECTOR sphere;
    unsigned int * pSpec;

    clip = true;
    wb_id = DAT_004ea140.mWb_id;
    pTag = mpParts->pTag_ref_wb[wb_id];
    if (mpOya_model == 0) pPos = mpCenter;
    else pPos = mpOya_model->mpCenter;

    if (Vu0_rot_trans_pers_NClip_Zofs(cv, *pPos, DAT_004d38b0, 0x70001cec, 0)) {
        depth = (cv[2] < 0) ? 0 : cv[2];
    } else {
        depth = 0;
    }

    for (i = 0; i < mParts_num; i++) {
        flg = false;
        if (mAttribute & 0x80000000) flg = true;
        if (flg) parts_no = mParts_num - i - 1;
        else parts_no = i;
        pParts = &mpParts[parts_no];
        attr = pParts->Attribute;
        pParts_tbl = &mpMod->Parts_tbl[parts_no];
        if (pParts->Be_flg == 0) continue;
        if (attr & 0x8000000) continue;

        if (attr & 0x40) get_culling_shpere(this, sphere, parts_no);
        if (mAttribute & 0x200000) { attr &= 0xfffddfff; attr |= 0x4; }
        if (mAttribute & 0x80) { attr &= 0xfffddfff; attr |= 0x100; }

        if (attr & 0x400) {
            pParts->Vu_type = 15;
            pMem = (unsigned int *)packet_malloc(&DAT_004ea140, 80);
            *(unsigned long *)pParts->pTag_micro_wb[wb_id] = *mppMicro[pParts->Vu_type];
            make_semi_parts_trans(this, pMem, pParts, wb_id);
            pParts->pTag_next_wb[wb_id]->addr = (unsigned int)(pParts->pTag_next_wb[wb_id] + 1);
            ot_semi_entry(&DAT_004d3b70, pMem, (unsigned int *)(pParts->pTag_next_wb[wb_id] + 1), depth, 0);
        } else if (attr & 0x200) {
            pMem = (unsigned int *)packet_malloc(&DAT_004ea140, 256);
            *(unsigned long *)pParts->pTag_micro_wb[wb_id] = *mppMicro[14];
            make_mask_parts_trans(this, pMem, pParts, wb_id);
            pParts->pTag_next_wb[wb_id]->addr = (unsigned int)(pParts->pTag_next_wb[wb_id] + 1);
            ot_semi_entry(&DAT_004d3b70, pMem, pMem + 60, depth, 0);
        } else if (attr & 0x100) {
            pMem = (unsigned int *)packet_malloc(&DAT_004ea140, 32);
            pSpec = (unsigned int *)packet_malloc(&DAT_004ea140, 416);
            ((unsigned long *)pMem)[0] = DMA_ADDR_TAG(pParts->pTag_group_wb[wb_id], 0x20000000);
            ((unsigned long *)pMem)[1] = 0;
            ((unsigned long *)pMem)[2] = 0x60000000;
            ((unsigned long *)pMem)[3] = 0;
            *(unsigned long *)(pParts->pTag_next_wb[wb_id] + 1) = DMA_ADDR_TAG(pMem + 4, 0x20000000);
            pParts->Vu_type = 11;
            *(unsigned long *)pParts->pTag_micro_wb[wb_id] = *mppMicro[pParts->Vu_type];
            make_specular_parts_trans2(this, pSpec, pParts, 0, wb_id, 1);
            pSpec[2] = 0x11000000;
            *(unsigned long *)(pSpec + 80) = DMA_ADDR_TAG(pMem, 0x50000000);
            pParts->pTag_next_wb[wb_id]->addr = (unsigned int)(pParts->pTag_next_wb[wb_id] + 1);
            *(unsigned long *)(pParts->pTag_next_wb[wb_id] + 1) = DMA_ADDR_TAG(pMem + 4, 0x20000000);
            pParts->pTag_next_wb[wb_id]->addr = (unsigned int)(pParts->pTag_next_wb[wb_id] + 1);
            ot_semi_entry(&DAT_004d3b70, pSpec, pSpec + 100, depth, 3);
        } else if (attr & 0x20000) {
            pParts->Vu_type = 12;
            if (attr & 0x40) {
                if (Vu0ViewClipFlagNeg(DAT_004d3ab0, sphere) & 0xf0) pParts->Vu_type = 13;
            }
            pMem = (unsigned int *)packet_malloc(&DAT_004ea140, 368);
            *(unsigned long *)pParts->pTag_micro_wb[wb_id] = *mppMicro[pParts->Vu_type];
            make_specular_parts_trans3(this, pMem, pParts, pParts_tbl, wb_id);
            pTag->addr = (unsigned int)pMem;
            pTag = pParts->pTag_next_wb[wb_id];
        } else if (attr & 0x80) {
            pParts->Vu_type = 10;
            pMem = (unsigned int *)packet_malloc(&DAT_004ea140, 336);
            *(unsigned long *)pParts->pTag_micro_wb[wb_id] = *mppMicro[pParts->Vu_type];
            make_refract_parts_trans(this, pMem, pParts, wb_id);
            pParts->pTag_next_wb[wb_id]->addr = (unsigned int)(pParts->pTag_next_wb[wb_id] + 1);
            ot_semi_entry_prim(&DAT_004d3b70, pMem, pMem + 80, depth);
        } else if (attr & 0x1) {
            pParts->Vu_type = clip ? 0 : 1;
            if (attr & 0x4) pParts->Vu_type = 2;
            if (attr & 0x40) {
                if (Vu0ViewClipFlagNeg(DAT_004d3ab0, sphere) & 0xf0) {
                    if (attr & 0x4) pParts->Vu_type = 4;
                    else pParts->Vu_type = 3;
                }
            }
            if (attr & 0x4000) pParts->Vu_type = 18;
            *(unsigned long *)pParts->pTag_micro_wb[wb_id] = *mppMicro[pParts->Vu_type];
            if (pParts->Vu_type == 3 || pParts->Vu_type == 4) {
                pMem = (unsigned int *)packet_malloc(&DAT_004ea140, 176);
                make_scis_parts_trans(this, pMem, pParts, wb_id);
            } else {
                pMem = (unsigned int *)packet_malloc(&DAT_004ea140, 80);
                make_semi_parts_trans(this, pMem, pParts, wb_id);
            }
            if (!(mAttribute & 0x80000000)) {
                pParts->pTag_next_wb[wb_id]->addr = (unsigned int)(pParts->pTag_next_wb[wb_id] + 1);
                if (attr & 0x10000000) {
                    ot_semi_entry_prim(&DAT_004d3b70, pMem, (unsigned int *)(pParts->pTag_next_wb[wb_id] + 1), depth);
                } else {
                    ot_semi_entry(&DAT_004d3b70, pMem, (unsigned int *)(pParts->pTag_next_wb[wb_id] + 1), depth, 0);
                }
            } else {
                pTag->addr = (unsigned int)pMem;
                pTag = pParts->pTag_next_wb[wb_id];
            }
        } else {
            pParts->Vu_type = clip ? 0 : 1;
            if (attr & 0x4) pParts->Vu_type = 2;
            if (attr & 0x40) {
                if (Vu0ViewClipFlagNeg(DAT_004d3ab0, sphere) & 0xf0) {
                    if (attr & 0x4) pParts->Vu_type = 4;
                    else pParts->Vu_type = 3;
                }
            }
            if (attr & 0x4000) pParts->Vu_type = 18;
            if (pParts->Vu_type == 3 || pParts->Vu_type == 4) {
                pMem = (unsigned int *)packet_malloc(&DAT_004ea140, 176);
                make_scis_parts_trans(this, pMem, pParts, wb_id);
                pTag->addr = (unsigned int)pMem;
            } else {
                pTag->addr = (unsigned int)pParts->pTag_head_wb[wb_id];
            }
            pTag = pParts->pTag_next_wb[wb_id];
            *(unsigned long *)pParts->pTag_micro_wb[wb_id] = *mppMicro[pParts->Vu_type];
        }
    }
    pTag->addr = (unsigned int)mpTag_end;
    mpTag_end->I64[0] = 0x70000000;
}

#endif
