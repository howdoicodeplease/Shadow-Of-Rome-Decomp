// Recovered from c_model_base.cpp: shape_move_parts_init at 0x221500, 296 bytes.
// shape_move_parts_init matched (group2)

#ifndef RECOVERED_SHAPE_MOVE_PARTS_INIT_CPP
#define RECOVERED_SHAPE_MOVE_PARTS_INIT_CPP

// classMODEL_BASE::shape_move_parts_init at 0x221500 (c_model_base.cpp).

struct MOD_VERTEX { float v[3]; };
struct MOD_NORMAL { float v[3]; };

struct MOD_GROUP_TBL {
    unsigned short mEntry_num;     // +0x0
    unsigned short _pad_2;
    MOD_VERTEX * mpVert;           // +0x4
    MOD_NORMAL * mpNorm;           // +0x8
};

struct MD_OBJ_CHUNK_TRANS {
    MOD_GROUP_TBL * mpGroup_tbl[2];
};

struct MD_PARTS_WORK {
    unsigned char m0;
    unsigned char mGroup_num;      // +0x1
    unsigned char _pad_2[0x14 - 2];
    MD_OBJ_CHUNK_TRANS * mpCt;     // +0x14
    unsigned char _pad_18[0x180 - 0x18];
};

class classMODEL_BASE {
public:
    unsigned char _pad_0[0x7c];
    MD_PARTS_WORK * mpParts;       // +0x7c
    unsigned char * shape_move_parts_init(unsigned int parts_no, unsigned char * pBuf);
};

extern "C" void * memcpy(void *, const void *, unsigned int);

#define ALIGN16(p) ((unsigned char *)(((unsigned int)(p) + 15) & ~15))

unsigned char * classMODEL_BASE::shape_move_parts_init(unsigned int parts_no, unsigned char * pBuf)
{
    MD_PARTS_WORK * pParts;
    MOD_GROUP_TBL * pGroup_tbl;
    unsigned int group_no;
    unsigned int group_num;
    unsigned int wb_id;

    pParts = &mpParts[parts_no];
    group_num = pParts->mGroup_num;
    group_no = 0;
    do {
        for (wb_id = 0; wb_id < 2; wb_id++) {
            pGroup_tbl = pParts->mpCt[group_no].mpGroup_tbl[wb_id];
            memcpy(pBuf, pGroup_tbl->mpVert, pGroup_tbl->mEntry_num * sizeof(MOD_VERTEX));
            pGroup_tbl->mpVert = (MOD_VERTEX *)pBuf;
            pBuf += pGroup_tbl->mEntry_num * sizeof(MOD_VERTEX);
            pBuf = ALIGN16(pBuf);
            memcpy(pBuf, pGroup_tbl->mpNorm, pGroup_tbl->mEntry_num * sizeof(MOD_NORMAL));
            pGroup_tbl->mpNorm = (MOD_NORMAL *)pBuf;
            pBuf += pGroup_tbl->mEntry_num * sizeof(MOD_NORMAL);
            pBuf = ALIGN16(pBuf);
        }
        group_no++;
    } while (group_no < group_num);
    return pBuf;
}

#endif
