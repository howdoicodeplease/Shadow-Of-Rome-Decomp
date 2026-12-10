// Recovered from c_model.cpp: v_tag_chunk_trans_update at 0x14e290, 172 bytes.
// v_tag_chunk_trans_update matched (group2)

#ifndef RECOVERED_V_TAG_CHUNK_TRANS_UPDATE_CPP
#define RECOVERED_V_TAG_CHUNK_TRANS_UPDATE_CPP

// classMODEL::v_tag_chunk_trans_update at 0x14e290 (c_model.cpp).

struct DMA_VIF {
    unsigned int m0;
    void * mAddr;
    unsigned int m8;
    unsigned int mc;
};

struct MOD_VERTEX { float v[3]; };
struct MOD_NORMAL { float v[3]; };
struct MOD_TEX { unsigned char v[4]; };
struct MOD_MATRIX { unsigned char v[2]; };
struct MOD_MATRIX_W { unsigned char v[2]; };

struct MOD_OBJ_GROUP_TBL {
    unsigned short mEntry_num;  // +0x0
    unsigned short _pad_2;
    MOD_VERTEX * mpVert;        // +0x4
    MOD_NORMAL * mpNorm;        // +0x8
    MOD_TEX * mpTex;            // +0xc
    MOD_MATRIX * mpMat;         // +0x10
    MOD_MATRIX_W * mpMat_w;     // +0x14
};

struct MD_OBJ_CHUNK_TRANS {
    MOD_OBJ_GROUP_TBL * mpGroup_tbl[2];
};

struct MD_PARTS_WORK {
    unsigned char m0;
    unsigned char mGroup_num;           // +0x1
    unsigned char _pad_2[0x14 - 2];
    MD_OBJ_CHUNK_TRANS * mpCt;          // +0x14
    unsigned char _pad_18[0x48 - 0x18];
    DMA_VIF * mpGroup_tag[2];           // +0x48
    unsigned char _pad_50[0x180 - 0x50];
};

class classMODEL {
public:
    unsigned char _pad_0[104];
    unsigned short mParts_num;  // +0x68
    unsigned char _pad_6a[0x7c - 0x6a];
    MD_PARTS_WORK * mpParts;    // +0x7c
    void v_tag_chunk_trans_update(unsigned int wb_id);
};

void classMODEL::v_tag_chunk_trans_update(unsigned int wb_id)
{
    MD_PARTS_WORK * pParts;
    DMA_VIF * pGroup_tag;
    MD_OBJ_CHUNK_TRANS * pCt;
    int parts_num;
    int group_no;
    int group_num;
    int entry_num;
    MOD_VERTEX * pMd_vert;
    MOD_NORMAL * pMd_norm;
    MOD_TEX * pMd_tex;
    MOD_MATRIX * pMd_mat;
    MOD_MATRIX_W * pMd_mat_w;
    MOD_OBJ_GROUP_TBL * pGroup_tbl;

    pParts = mpParts;
    parts_num = mParts_num;
    do {
        pGroup_tag = pParts->mpGroup_tag[wb_id];
        group_num = pParts->mGroup_num;
        group_no = 0;
        do {
            pCt = pParts->mpCt;
            pGroup_tag++;
            pGroup_tbl = pCt[group_no].mpGroup_tbl[wb_id];
            pMd_vert = pGroup_tbl->mpVert;
            pMd_norm = pGroup_tbl->mpNorm;
            pMd_tex = pGroup_tbl->mpTex;
            pMd_mat = pGroup_tbl->mpMat;
            pMd_mat_w = pGroup_tbl->mpMat_w;
            entry_num = pGroup_tbl->mEntry_num;
            do {
                pGroup_tag[3].mAddr = pMd_mat;
                pGroup_tag[4].mAddr = pMd_vert;
                pGroup_tag[5].mAddr = pMd_tex;
                pGroup_tag[6].mAddr = pMd_norm;
                pGroup_tag[7].mAddr = pMd_mat_w;
                entry_num -= 24;
                pMd_mat += 24;
                pMd_vert += 24;
                pMd_tex += 24;
                pMd_norm += 24;
                pMd_mat_w += 24;
                pGroup_tag += 9;
            } while (entry_num > 0);
            group_no++;
        } while (group_no < group_num);
        parts_num--;
        pParts++;
    } while (parts_num > 0);
}

#endif
