// Recovered from c_scr.cpp: entry at 0x223ac0, 880 bytes.
// DeepSeek rewrite: light_hit_check takes the model and part pointers and loads mpLc, then pSphere, inside the inline

#ifndef RECOVERED_ENTRY_CPP
#define RECOVERED_ENTRY_CPP

// Recovered from c_scr.cpp: classSCR::entry at 0x223ac0, 880 bytes.
// Queues the scene model for drawing: for every visible part it picks the
// VU micro code (lit when the part's sphere touches a point light), sets
// the texture filter, and links a small DMA chain (part data, micro code,
// call) into the OT; then it links the first transfer with the light
// colour and light vector matrices.

#ifndef RECOVERED_SCR_ENTRY_CPP
#define RECOVERED_SCR_ENTRY_CPP

class QWORD;

struct DMA_TAG {
    unsigned long tag;
};

struct DMA_VIF {
    unsigned long tag;
    unsigned int vif0;
    unsigned int vif1;
};

struct DMA_TAG_Q {
    unsigned long tag;
    unsigned long vif;
};

struct MAT44 {
    float m[4][4];
};

struct SPHERE {
    float x, y, z, r;
};

struct MD_PARTS_WORK {
    unsigned char Be_flg;
    unsigned char Group_num;
    unsigned char Vu_type;          // +0x02
    unsigned char Mime_flag;
    unsigned int Attribute;         // +0x04
    unsigned char _pad_8[0x68 - 0x8];
    DMA_TAG *pTag_call_wb[2];       // +0x68
    unsigned char _pad_70[0x80 - 0x70];
    SPHERE *pSphere;                // +0x80
    unsigned char _pad_84[0x90 - 0x84];
    unsigned char Parts_env[0x180 - 0x90]; // +0x90
};

struct MOD_PARTS_TBL {
    unsigned char _pad_0[0x2c];
    short m2c;                      // +0x2c
    unsigned short m2e;             // +0x2e
    unsigned char _pad_30[0x50 - 0x30];
};

struct MOD_HEAD {
    unsigned char _pad_0[0x10];
    MOD_PARTS_TBL Parts_tbl[1];     // +0x10
};

struct MD_SCR_PARTS_TRANS {
    DMA_VIF Parts;                  // +0x00
    DMA_TAG_Q Micro;                // +0x10
    DMA_TAG_Q Call;                 // +0x20
    DMA_TAG_Q End;                  // +0x30
};

struct MD_SCR_FIRST_TRANS {
    DMA_VIF Fenv;                   // +0x00
    DMA_VIF Light_tag;              // +0x10
    MAT44 Lc;                       // +0x20
    MAT44 Lv;                       // +0x60
    DMA_VIF End;                    // +0xa0
};

class classMODEL_BASE {
public:
    unsigned char _pad_0[0x68];
    unsigned short mParts_num;      // +0x68
    unsigned char _pad_6a[0x78 - 0x6a];
    MOD_HEAD *mpMod;                // +0x78
    MD_PARTS_WORK *mpParts;         // +0x7c
    unsigned char _pad_80[0x15c - 0x80];
    float (*mpLc)[4];               // +0x15c
    float (*mpLv)[4];               // +0x160
    unsigned char _pad_164[0x180 - 0x164];
    void *(mpFenv_wb[2]);           // +0x180
    MAT44 *(mpLc_wb[2]);            // +0x188
    MAT44 *(mpLv_wb[2]);            // +0x190
    unsigned char _pad_198[0x1a0 - 0x198];
    DMA_TAG **mVu_code_tbl;         // +0x1a0
    void set_parts_vu_type(unsigned int parts_no, unsigned int vu_type);
    void set_parts_tex1(unsigned int parts_no, unsigned int lcm, unsigned int lv,
                        unsigned int mmag, unsigned int mmin, unsigned int l,
                        unsigned int k);
};

class classMODEL_SCR : public classMODEL_BASE {
};

class classSYSTEM {
public:
    unsigned char _pad_0[0xa];
    unsigned char mWb_id;           // +0x0a
    unsigned char _pad_b[0x2c - 0xb];
    unsigned int mFlag;             // +0x2c
    void *packet_malloc(unsigned int size);
};

class classSCR {
public:
    classMODEL_SCR *mpModel;        // +0x0
    unsigned char _pad_4[0x2210 - 4];
    unsigned int mLight_num;        // +0x2210
    void entry(QWORD *pOt);
};

extern classSYSTEM DAT_004ea140;
void Dma_ot_entry(void *pOt, void *pStart, void *pEnd);

#define DMA_ADDR(a) ((unsigned long)((unsigned int)(a) & 0xfffffff) << 32)

static inline int light_hit_check(unsigned int j, unsigned int num, float (*pLv)[4], classMODEL_SCR *pMod, MD_PARTS_WORK *pPartsW)
{
    float (*pLc)[4] = pMod->mpLc;
    SPHERE *pSph = pPartsW->pSphere;
    do {
        float dx = pLv[0][j] - pSph->x;
        float dy = pLv[1][j] - pSph->y;
        float dz = pLv[2][j] - pSph->z;
        float r = pSph->r + pLc[j][3];
        if (dx * dx + dy * dy + dz * dz < r * r) {
            return 2;
        }
    } while (++j < num);
    return 0;
}

void classSCR::entry(QWORD *pOt)
{
    int wb_id;
    classMODEL_SCR *pModel;
    unsigned int i;
    MOD_PARTS_TBL *pParts_tbl;
    MD_PARTS_WORK *pParts;
    unsigned int vu_type;
    MD_SCR_PARTS_TRANS *pChain_tag;
    MD_SCR_FIRST_TRANS *pFt;
    DMA_VIF *pOt_link;

    wb_id = DAT_004ea140.mWb_id;
    pModel = mpModel;
    mLight_num = 0;
    if (DAT_004ea140.mFlag & 0x80000000) {
        return;
    }
    for (i = 0; i < pModel->mParts_num; i++) {
        pParts_tbl = &pModel->mpMod->Parts_tbl[i];
        pParts = &pModel->mpParts[i];
        if (pParts->Attribute & 0x08200000) {
            continue;
        }
        vu_type = (pParts->Attribute & 4) != 0;
        if (mLight_num) {
            vu_type += light_hit_check(0, mLight_num, mpModel->mpLv, mpModel, pParts);
        }
        pModel->set_parts_vu_type(i, vu_type + 11);
        if (pParts->Attribute & 0x20) {
            pModel->set_parts_tex1(i, 0, pParts_tbl->m2e, 1, 5, 0, pParts_tbl->m2c);
        }
        pChain_tag = (MD_SCR_PARTS_TRANS *)DAT_004ea140.packet_malloc(64);
        pChain_tag->Parts.tag = DMA_ADDR(pParts->Parts_env) | 0x30000004;
        pChain_tag->Parts.vif0 = 0x10000000;
        pChain_tag->Parts.vif1 = 0x50000004;
        pChain_tag->Micro.tag = pModel->mVu_code_tbl[pParts->Vu_type]->tag;
        pChain_tag->Micro.vif = 0;
        pChain_tag->Call.tag = pModel->mpParts[i].pTag_call_wb[wb_id]->tag;
        pChain_tag->Call.vif = 0;
        pChain_tag->End.tag = 0x70000000;
        pChain_tag->End.vif = 0;
        Dma_ot_entry(pOt, pChain_tag, &pChain_tag->End);
    }
    pFt = (MD_SCR_FIRST_TRANS *)DAT_004ea140.packet_malloc(176);
    pOt_link = &pFt->End;
    pFt->Fenv.tag = DMA_ADDR(pModel->mpFenv_wb[wb_id]) | 0x30000003;
    pFt->Fenv.vif0 = 0;
    pFt->Fenv.vif1 = 0x50000003;
    pFt->Light_tag.tag = 0x10000008;
    pFt->Light_tag.vif0 = 0x01000404;
    pFt->Light_tag.vif1 = 0x6c0803f8;
    pFt->Lc = *pModel->mpLc_wb[wb_id];
    pFt->Lv = *pModel->mpLv_wb[wb_id];
    pOt_link->tag = 0x70000000;
    pOt_link->vif0 = 0;
    pOt_link->vif1 = 0;
    Dma_ot_entry(pOt, pFt, pOt_link);
}

#endif

#endif
