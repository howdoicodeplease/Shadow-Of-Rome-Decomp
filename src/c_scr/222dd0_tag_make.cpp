// Recovered from c_scr.cpp: tag_make at 0x222dd0, 1196 bytes.
// outer wb_id loop is a do-while: pParts->mpX[wb_id] then gets its own derived IV (off + pParts), retail locals only (no pTop/i)

#ifndef RECOVERED_TAG_MAKE_CPP
#define RECOVERED_TAG_MAKE_CPP

// classMODEL_SCR::tag_make at 0x222dd0, 1196 bytes (c_scr.cpp).
// Builds the per-parts DMA chain for both write buffers: a ref tag to the
// parts transfer data, a call/next/end stub and, per group, a ref to the
// group environment followed by one 8-qword micro packet per 20 entries.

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
struct MOD_RGBF { unsigned char v[4]; };

struct MOD_SCR_GROUP_TBL {
    unsigned short mEntry_num;  // +0x0
    unsigned short _pad_2;
    MOD_VERTEX *mpVert;         // +0x4
    MOD_NORMAL *mpNorm;         // +0x8
    MOD_TEX *mpTex;             // +0xc
    MOD_RGBF *mpRgbf;           // +0x10
};

struct MD_SCR_CHUNK_TRANS {
    MOD_SCR_GROUP_TBL *mpGroup_tbl[2];
};

struct MD_SCR_GROUP_ENV {
    void *mpEnv;
};

struct MD_SCR_FIRST_ENV;

struct MD_PARTS_WORK {
    unsigned char m0;
    unsigned char mGroup_num;           // +0x1
    unsigned char mTrans_sel;           // +0x2
    unsigned char _pad_3;
    unsigned int mFlag;                 // +0x4
    unsigned char _pad_8[4];
    MD_SCR_GROUP_ENV *mpGroup_env_tbl;  // +0xc
    unsigned char _pad_10[4];
    MD_SCR_CHUNK_TRANS *mpCt;           // +0x14
    unsigned char _pad_18[0x38 - 0x18];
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

struct MD_SCR_TRANS_TBL {
    u_long *mpData[2];
};

class classMODEL_SCR {
public:
    unsigned char _pad_0[0x68];
    unsigned short mParts_num;          // +0x68
    unsigned char _pad_6a[0x7c - 0x6a];
    MD_PARTS_WORK *mpParts;             // +0x7c
    unsigned char _pad_80[0x1a0 - 0x80];
    MD_SCR_TRANS_TBL *mpTrans_tbl;      // +0x1a0
    unsigned char *set_first_trans(MD_SCR_FIRST_ENV *pEnv, unsigned int wb_id);
    unsigned char *tag_make(void *pBuf);
};

unsigned char *classMODEL_SCR::tag_make(void *pBuf)
{
    MOD_SCR_GROUP_TBL *pGroup_tbl;
    MD_SCR_CHUNK_TRANS *pCt;
    MD_PARTS_WORK *pParts;
    MD_SCR_GROUP_ENV *ppGroup_env_tbl;
    DMA_VIF *pGroup_tag;
    int entry_num;
    unsigned int parts_no;
    unsigned int group_no;
    unsigned int group_num;
    unsigned int wb_id;
    DMA_VIF *pMicro;
    MD_PARTS_TRANS *pParts_trans;
    QWORD *pCall;
    MOD_VERTEX *pMd_vert;
    MOD_NORMAL *pMd_norm;
    MOD_TEX *pMd_tex;
    MOD_RGBF *pMd_rgbf;

    pBuf = (void *)(((unsigned int)pBuf + 15) & ~15);
    wb_id = 0;
    do {
        pBuf = set_first_trans((MD_SCR_FIRST_ENV *)pBuf, wb_id);
        pParts = mpParts;
        parts_no = mParts_num;
        do {
            pParts_trans = (MD_PARTS_TRANS *)pBuf;
            pParts->mpParts_trans[wb_id] = pParts_trans;
            pParts->mpTrans_top[wb_id] = pParts_trans;
            pParts_trans->mTag.mTag = ((u_long)(unsigned int)pParts->mTrans & 0xfffffff) << 32 | 0x30000007;
            pParts_trans->mTag.mVif0 = 0x10000000;
            pParts_trans->mTag.mVif1 = 0x50000004;
            pParts_trans = (MD_PARTS_TRANS *)pBuf + 1;
            pParts->mpTrans_data[wb_id] = (u_long *)pParts_trans;
            pBuf = pParts_trans + 1;
            if (pParts->mFlag & 4) {
                pParts->mTrans_sel = 1;
                ((u_long *)pParts_trans)[0] = *mpTrans_tbl->mpData[1];
            } else {
                pParts->mTrans_sel = 0;
                ((u_long *)pParts_trans)[0] = *mpTrans_tbl->mpData[0];
            }
            ((u_long *)pParts_trans)[1] = 0;
            pCall = (QWORD *)pBuf;
            pParts->mpCall[wb_id] = pCall;
            pCall[0].I64[0] = ((u_long)(unsigned int)&pCall[3] & 0xfffffff) << 32 | 0x50000000;
            pCall[0].I64[1] = 0;
            pCall[1].I64[0] = ((u_long)(unsigned int)&pCall[2] & 0xfffffff) << 32 | 0x20000000;
            pCall[1].I64[1] = 0;
            pCall[2].I64[0] = 0x70000000;
            pCall[2].I64[1] = 0;
            pParts->mpCall_next[wb_id] = pCall[1].I64;
            ppGroup_env_tbl = pParts->mpGroup_env_tbl;
            pGroup_tag = (DMA_VIF *)&pCall[3];
            pParts->mpGroup_tag[wb_id] = pGroup_tag;
            group_num = pParts->mGroup_num;
            group_no = 0;
            do {
                pCt = pParts->mpCt;
                pGroup_tbl = pCt[group_no].mpGroup_tbl[wb_id];
                pGroup_tag->mTag = ((u_long)(unsigned int)ppGroup_env_tbl->mpEnv & 0xfffffff) << 32 | 0x30000004;
                ppGroup_env_tbl++;
                pGroup_tag->mVif0 = 0x10000000;
                pGroup_tag->mVif1 = 0x50000004;
                pMicro = pGroup_tag + 1;
                pMd_vert = pGroup_tbl->mpVert;
                pMd_norm = pGroup_tbl->mpNorm;
                pMd_tex = pGroup_tbl->mpTex;
                pMd_rgbf = pGroup_tbl->mpRgbf;
                entry_num = pGroup_tbl->mEntry_num;
                do {
                    pMicro[0].mTag = 0x10000002;
                    pMicro[0].mVif0 = 0;
                    pMicro[0].mVif1 = 0;
                    ((unsigned int *)&pMicro[1])[0] = 0x20000000;
                    ((unsigned int *)&pMicro[1])[1] = 0;
                    pMicro[1].mVif0 = 0x01000404;
                    pMicro[1].mVif1 = 0x6c018000;
                    ((u_long *)&pMicro[2])[0] = 0x3000000000008000;
                    ((u_long *)&pMicro[2])[1] = 0;
                    ((GIF_TAG *)&pMicro[2])->REGS0 = 2;
                    ((GIF_TAG *)&pMicro[2])->REGS1 = 1;
                    ((GIF_TAG *)&pMicro[2])->REGS2 = 4;
                    if (entry_num >= 20)
                        ((GIF_TAG *)&pMicro[2])->NLOOP = 20;
                    else
                        ((GIF_TAG *)&pMicro[2])->NLOOP = entry_num;
                    pMicro[3].mTag = ((u_long)(unsigned int)pMd_rgbf & 0xfffffff) << 32 | 0x30000005;
                    pMicro[3].mVif0 = 0x01000104;
                    pMicro[3].mVif1 = 0x6e14c004;
                    pMicro[4].mTag = ((u_long)(unsigned int)pMd_vert & 0xfffffff) << 32 | 0x3000000f;
                    pMicro[4].mVif0 = 0;
                    pMicro[4].mVif1 = 0x78148001;
                    pMicro[5].mTag = ((u_long)(unsigned int)pMd_tex & 0xfffffff) << 32 | 0x30000005;
                    pMicro[5].mVif0 = 0;
                    pMicro[5].mVif1 = 0x6514c003;
                    pMicro[6].mTag = ((u_long)(unsigned int)pMd_norm & 0xfffffff) << 32 | 0x3000000f;
                    pMicro[6].mVif0 = 0;
                    pMicro[6].mVif1 = 0x78148002;
                    pMicro[7].mTag = ((u_long)(unsigned int)&pMicro[8] & 0xfffffff) << 32 | 0x20000000;
                    pMicro[7].mVif0 = 0x17000000;
                    pMicro[7].mVif1 = 0x01000404;
                    entry_num -= 20;
                    pMd_vert += 20;
                    pMd_norm += 20;
                    pMd_tex += 20;
                    pMd_rgbf += 20;
                    pMicro += 8;
                } while (entry_num > 0);
                pGroup_tag = pMicro;
                group_no++;
            } while (group_no < group_num);
            pGroup_tag->mTag = 0x60000000;
            pGroup_tag->mVif0 = 0x11000000;
            pGroup_tag->mVif1 = 0;
            pBuf = pGroup_tag + 1;
            pParts++;
        } while (--parts_no != 0);
    } while (++wb_id < 2);
    return (unsigned char *)pBuf;
}

#endif
