// Recovered from c_model.cpp: tag_make at 0x1508c0, 1456 bytes.
// pCt is the chunk packet pointer, pMicro the env-plus tag, pBuf reused in the parts loop

#ifndef RECOVERED_TAG_MAKE_CPP
#define RECOVERED_TAG_MAKE_CPP

// classMODEL::tag_make at 0x1508c0, 1456 bytes (c_model.cpp).
// Builds the per-parts DMA chain for both write buffers: a ref tag to the
// parts transfer data, a call/next/end stub and, per group, a ref to the
// group environment (plus the env-plus ref when Attribute & 0x20000)
// followed by one 9-qword chunk packet per 24 entries.
// pCt is the chunk packet pointer (MD_OBJ_CHUNK_TRANS is the packet, per the
// retail DWARF), pMicro the env-plus tag, pBuf the transfer-data qword.

typedef unsigned long u_long;

union QWORD {
    u_long I64[2];
    unsigned int I32[4];
    unsigned short I16[8];
    unsigned char I8[16];
};

struct GIF_TAG {
    u_long NLOOP : 15;
    u_long EOP : 1;
    u_long pad16 : 16;
    u_long id : 14;
    u_long PRE : 1;
    u_long PRIM : 11;
    u_long FLG : 2;
    u_long NREG : 4;
    u_long REGS0 : 4;
    u_long REGS1 : 4;
    u_long REGS2 : 4;
    u_long REGS3 : 4;
    u_long REGS4 : 4;
    u_long REGS5 : 4;
    u_long REGS6 : 4;
    u_long REGS7 : 4;
    u_long REGS8 : 4;
    u_long REGS9 : 4;
    u_long REGS10 : 4;
    u_long REGS11 : 4;
    u_long REGS12 : 4;
    u_long REGS13 : 4;
    u_long REGS14 : 4;
    u_long REGS15 : 4;
};

struct DMA_VIF {
    u_long mTag;
    unsigned int mVif0;
    unsigned int mVif1;
};

struct MD_PARTS_TRANS {
    DMA_VIF mTag;
};

struct MOD_VERTEX { float v[3]; };
struct MOD_NORMAL { float v[3]; };
struct MOD_TEX { unsigned char v[4]; };
struct MOD_MATRIX { unsigned char v[2]; };
struct MOD_MATRIX_W { unsigned char v[2]; };

struct MOD_OBJ_GROUP_TBL {
    unsigned short mEntry_num;  // +0x0
    unsigned short _pad_2;
    MOD_VERTEX *mpVert;         // +0x4
    MOD_NORMAL *mpNorm;         // +0x8
    MOD_TEX *mpTex;             // +0xc
    MOD_MATRIX *mpMat;          // +0x10
    MOD_MATRIX_W *mpMat_w;      // +0x14
};

// One micro packet (9 qwords) per 24 entries. Retail DWARF: QWORD Head[3],
// then a DMA_TAG + VIF_CODE[2] each for Mat, Vert, Uv, Norm, Mw and End.
struct MD_OBJ_CHUNK_TRANS {
    DMA_VIF m[9];
};

struct MD_OBJ_GROUP_ENV {
    void *mpEnv;
};

struct MD_OBJ_GROUP_ENV_PLUS {
    void *mpEnv;
};

struct MD_OBJ_FIRST_ENV;

struct MD_PARTS_WORK {
    unsigned char m0;
    unsigned char mGroup_num;           // +0x1
    unsigned char mTrans_sel;           // +0x2
    unsigned char _pad_3;
    unsigned int mFlag;                 // +0x4
    unsigned char _pad_8[4];
    MD_OBJ_GROUP_ENV *mpGroup_env_tbl;  // +0xc
    unsigned char _pad_10[4];
    MOD_OBJ_GROUP_TBL *(*mppGroup_tbl)[2]; // +0x14
    unsigned char _pad_18[0x24 - 0x18];
    MD_OBJ_GROUP_ENV_PLUS *mpGroup_env_p_tbl[2]; // +0x24
    unsigned char _pad_2c[4];
    unsigned int mFirst_adr[2];         // +0x30
    u_long *mpCall_next[2];             // +0x38
    MD_PARTS_TRANS *mpTrans_top[2];     // +0x40
    DMA_VIF *mpGroup_tag[2];            // +0x48
    u_long *mpTrans_data[2];            // +0x50
    MD_PARTS_TRANS *mpParts_trans[2];   // +0x58
    unsigned char _pad_60[8];
    QWORD *mpCall[2];                   // +0x68
    unsigned char _pad_70[0x90 - 0x70];
    QWORD mTrans[7];                    // +0x90
    unsigned char _pad_100[0x180 - 0x100];
};

struct MD_OBJ_TRANS_TBL {
    u_long *mpData[2];
};

class classMODEL {
public:
    unsigned char _pad_0[0x68];
    unsigned short mParts_num;          // +0x68
    unsigned char _pad_6a[0x7c - 0x6a];
    MD_PARTS_WORK *mpParts;             // +0x7c
    unsigned char _pad_80[0x168 - 0x80];
    unsigned char *mpFirst_env[2];      // +0x168
    DMA_VIF *mpTag_end[2];              // +0x170
    unsigned char _pad_178[0x1a0 - 0x178];
    MD_OBJ_TRANS_TBL *mpTrans_tbl;      // +0x1a0
    unsigned char *set_first_trans(MD_OBJ_FIRST_ENV *pEnv, unsigned int wb_id);
    unsigned char *tag_make(void *pBuf);
};

unsigned char *classMODEL::tag_make(void *pBuf)
{
    MOD_OBJ_GROUP_TBL *pGroup_tbl;
    MD_PARTS_WORK *pParts;
    MD_OBJ_GROUP_ENV *ppGroup_env_tbl;
    MD_OBJ_GROUP_ENV_PLUS *ppGroup_env_p_tbl;
    MD_OBJ_CHUNK_TRANS *pCt;
    DMA_VIF *pGroup_tag;
    int entry_num;
    unsigned int parts_no;
    unsigned int parts_num;
    unsigned int group_no;
    unsigned int group_num;
    unsigned int wb_id;
    DMA_VIF *pMicro;
    MD_PARTS_TRANS *pParts_trans;
    QWORD *pCall;
    MOD_VERTEX *pMd_vert;
    MOD_NORMAL *pMd_norm;
    MOD_TEX *pMd_tex;
    MOD_MATRIX *pMd_mat;
    MOD_MATRIX_W *pMd_mat_w;

    pBuf = (void *)(((unsigned int)pBuf + 15) & ~15);
    wb_id = 0;
    do {
        pParts_trans = (MD_PARTS_TRANS *)set_first_trans((MD_OBJ_FIRST_ENV *)pBuf, wb_id);
        pParts = mpParts;
        parts_no = 0;
        parts_num = mParts_num;
        do {
            pParts->mFirst_adr[wb_id] = (unsigned int)(mpFirst_env[wb_id] + 16) & 0xfffffff;
            pParts->mpParts_trans[wb_id] = pParts_trans;
            pParts->mpTrans_top[wb_id] = pParts_trans;
            pBuf = pParts_trans + 1;
            pParts_trans->mTag.mTag = ((u_long)(unsigned int)pParts->mTrans & 0xfffffff) << 32 | 0x30000007;
            pParts_trans->mTag.mVif0 = 0x10000000;
            pParts_trans->mTag.mVif1 = 0x50000004;
            pParts->mpTrans_data[wb_id] = (u_long *)pBuf;
            pParts->mTrans_sel = 0;
            ((u_long *)pBuf)[0] = *mpTrans_tbl->mpData[0];
            ((u_long *)pBuf)[1] = 0;
            pCall = (QWORD *)pBuf + 1;
            pParts->mpCall[wb_id] = pCall;
            pCall[0].I64[0] = ((u_long)(unsigned int)&pCall[3] & 0xfffffff) << 32 | 0x50000000;
            pCall[0].I64[1] = 0;
            pCall[1].I64[0] = ((u_long)(unsigned int)&pCall[2] & 0xfffffff) << 32 | 0x20000000;
            pCall[1].I64[1] = 0;
            pCall[2].I64[0] = 0x70000000;
            pCall[2].I64[1] = 0;
            pParts->mpCall_next[wb_id] = pCall[1].I64;
            ppGroup_env_tbl = pParts->mpGroup_env_tbl;
            ppGroup_env_p_tbl = pParts->mpGroup_env_p_tbl[wb_id];
            pGroup_tag = (DMA_VIF *)&pCall[3];
            pParts->mpGroup_tag[wb_id] = pGroup_tag;
            group_num = pParts->mGroup_num;
            group_no = 0;
            do {
                pGroup_tbl = pParts->mppGroup_tbl[group_no][wb_id];
                pCt = (MD_OBJ_CHUNK_TRANS *)(pGroup_tag + 1);
                pGroup_tag->mTag = ((u_long)(unsigned int)ppGroup_env_tbl->mpEnv & 0xfffffff) << 32 | 0x30000003;
                ppGroup_env_tbl++;
                pGroup_tag->mVif0 = 0x10000000;
                pGroup_tag->mVif1 = 0x50000003;
                if (pParts->mFlag & 0x20000) {
                    pMicro = (DMA_VIF *)pCt;
                    pCt = (MD_OBJ_CHUNK_TRANS *)(pMicro + 1);
                    pMicro->mTag = ((u_long)(unsigned int)ppGroup_env_p_tbl->mpEnv & 0xfffffff) << 32 | 0x3000000e;
                    ppGroup_env_p_tbl++;
                    pMicro->mVif0 = 0;
                    pMicro->mVif1 = 0x6c0e01ae;
                }
                pMd_vert = pGroup_tbl->mpVert;
                pMd_norm = pGroup_tbl->mpNorm;
                pMd_tex = pGroup_tbl->mpTex;
                pMd_mat = pGroup_tbl->mpMat;
                pMd_mat_w = pGroup_tbl->mpMat_w;
                entry_num = pGroup_tbl->mEntry_num;
                do {
                    pCt->m[0].mTag = 0x10000002;
                    pCt->m[0].mVif0 = 0;
                    pCt->m[0].mVif1 = 0;
                    ((unsigned int *)&pCt->m[1])[0] = 0x20000000;
                    ((unsigned int *)&pCt->m[1])[1] = 0xc0c0c0c0;
                    pCt->m[1].mVif0 = 0x01000404;
                    pCt->m[1].mVif1 = 0x6c018000;
                    ((u_long *)&pCt->m[2])[0] = 0x3000000000008000;
                    ((u_long *)&pCt->m[2])[1] = 0;
                    ((GIF_TAG *)&pCt->m[2])->REGS0 = 2;
                    ((GIF_TAG *)&pCt->m[2])->REGS1 = 1;
                    ((GIF_TAG *)&pCt->m[2])->REGS2 = 4;
                    if (entry_num >= 24)
                        ((GIF_TAG *)&pCt->m[2])->NLOOP = 24;
                    else
                        ((GIF_TAG *)&pCt->m[2])->NLOOP = entry_num;
                    pCt->m[3].mTag = ((u_long)(unsigned int)pMd_mat & 0xfffffff) << 32 | 0x30000003;
                    pCt->m[3].mVif0 = 0x01000204;
                    pCt->m[3].mVif1 = 0x6230c001;
                    pCt->m[4].mTag = ((u_long)(unsigned int)pMd_vert & 0xfffffff) << 32 | 0x30000012;
                    pCt->m[4].mVif0 = 0x01000104;
                    pCt->m[4].mVif1 = 0x78188001;
                    pCt->m[5].mTag = ((u_long)(unsigned int)pMd_tex & 0xfffffff) << 32 | 0x30000006;
                    pCt->m[5].mVif0 = 0;
                    pCt->m[5].mVif1 = 0x6518c003;
                    pCt->m[6].mTag = ((u_long)(unsigned int)pMd_norm & 0xfffffff) << 32 | 0x30000012;
                    pCt->m[6].mVif0 = 0;
                    pCt->m[6].mVif1 = 0x78188002;
                    pCt->m[7].mTag = ((u_long)(unsigned int)pMd_mat_w & 0xfffffff) << 32 | 0x30000003;
                    pCt->m[7].mVif0 = 0;
                    pCt->m[7].mVif1 = 0x6f188004;
                    pCt->m[8].mTag = ((u_long)(unsigned int)(pCt + 1) & 0xfffffff) << 32 | 0x20000000;
                    pCt->m[8].mVif0 = 0x17000000;
                    pCt->m[8].mVif1 = 0x01000404;
                    entry_num -= 24;
                    pMd_vert += 24;
                    pMd_norm += 24;
                    pMd_tex += 24;
                    pMd_mat += 24;
                    pMd_mat_w += 24;
                    pCt++;
                } while (entry_num > 0);
                pGroup_tag = (DMA_VIF *)pCt;
                group_no++;
            } while (group_no < group_num);
            pGroup_tag->mTag = 0x60000000;
            pGroup_tag->mVif0 = 0x11000000;
            pGroup_tag->mVif1 = 0;
            pParts_trans = (MD_PARTS_TRANS *)(pGroup_tag + 1);
            pParts++;
            parts_no++;
        } while (parts_no < parts_num);
        pGroup_tag = (DMA_VIF *)pParts_trans;
        pGroup_tag->mTag = 0x70000000;
        pGroup_tag->mVif0 = 0x11000000;
        pGroup_tag->mVif1 = 0;
        mpTag_end[wb_id] = pGroup_tag;
        pBuf = pGroup_tag + 1;
    } while (++wb_id < 2);
    return (unsigned char *)pBuf;
}

#endif
