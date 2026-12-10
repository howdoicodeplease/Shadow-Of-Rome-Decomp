// Recovered from c_model_base.cpp: parts_status_exec at 0x220b50, 2004 bytes.
// classMODEL_BASE::parts_status_exec; uses existing vu0.h Vu0IntToFloat in inline set_parts_base_color (as sibling 0x2216c0 does); mangled member defsyms, memcpy=0x125ba0

// Recovered from c_model_base.cpp: parts_status_exec at 0x220b50, 2004 bytes.
// classMODEL_BASE::parts_status_exec: apply each part's table attributes to
// its work area and move per-part vertex data into the work buffer.

#ifndef RECOVERED_PARTS_STATUS_EXEC_CPP
#define RECOVERED_PARTS_STATUS_EXEC_CPP

#include "include/vu0.h"

class classMODEL_BASE;
class MOD_TM_SEQ;

class QWORD {
public:
    unsigned long I64[2];
};

struct MD_PARTS_ENV {
    QWORD Gif_tag;                  // +0x00
    QWORD Test;                     // +0x10
    QWORD Alpha;                    // +0x20
    unsigned short Prim;            // +0x30
};

struct MD_OBJ_GROUP_ENV {
    QWORD Gif_tag;                  // +0x00
    QWORD Tex0;                     // +0x10
    QWORD Tex1;                     // +0x20
};

struct MOD_GROUP_TBL {
    unsigned short mEntry_num;      // +0x00
    unsigned short _pad_2;
    void * mpVert;                  // +0x04
    void * mpNorm;                  // +0x08
    void * mpUv;                    // +0x0c
    void * mpCol;                   // +0x10
    int m14;                        // +0x14
    int * mpShape;                  // +0x18
};

struct MD_OBJ_CHUNK_TRANS {
    MOD_GROUP_TBL * mpGroup_tbl[2];
};

struct MOD_PARTS_TBL {
    unsigned char _pad_0[0x1c];
    unsigned int Attr;              // +0x1c
    MOD_GROUP_TBL * pGroup_tbl;     // +0x20
    unsigned short m24;             // +0x24
    unsigned short Alpha;           // +0x26
    unsigned char Clut_a;           // +0x28
    unsigned char Clut_b;           // +0x29
    unsigned short Clut_c;          // +0x2a
    unsigned char _pad_2c[4];
    MOD_TM_SEQ * pTm_seq;           // +0x30
    unsigned char Tm_b;             // +0x34
    unsigned char Tm_a;             // +0x35
    unsigned char Base_r;           // +0x36
    unsigned char Base_g;           // +0x37
    unsigned char Base_b;           // +0x38
    unsigned char Col_flag;         // +0x39
    unsigned char _pad_3a;
    unsigned char Pb_alpha;         // +0x3b
    unsigned char _pad_3c[8];
    unsigned int Color;             // +0x44
    unsigned char _pad_48[8];
};

struct MOD_HEAD {
    unsigned char _pad_0[0x10];
    MOD_PARTS_TBL Parts_tbl[1];     // +0x10
};

struct MD_PARTS_WORK {
    unsigned char Be_flg;           // +0x00
    unsigned char Group_num;        // +0x01
    unsigned char Vu_type;          // +0x02
    unsigned char Mime_flag;        // +0x03
    unsigned int Attribute;         // +0x04
    MD_PARTS_ENV * pParts_env;      // +0x08
    MD_OBJ_GROUP_ENV ** ppGroup_env_tbl; // +0x0c
    unsigned char _pad_10[4];
    MD_OBJ_CHUNK_TRANS * mpCt;      // +0x14
    float Color_alpha;              // +0x18
    unsigned int Color_rgb;         // +0x1c
    unsigned char _pad_20[0x84 - 0x20];
    short Shape_num;                // +0x84
    unsigned char _pad_86[2];
    int Shape_data;                 // +0x88
    unsigned char _pad_8c[0xf0 - 0x8c];
    float mBase_color[3];           // +0xf0
    unsigned char _pad_fc[0x180 - 0xfc];
};

class classMD_SYS {
public:
    void clut_change_entry(unsigned int, unsigned int, unsigned int, unsigned int, classMODEL_BASE *);
    void tex_mover_entry(unsigned int, unsigned int, unsigned int, MOD_TM_SEQ *, classMODEL_BASE *);
};

extern "C" void * memcpy(void *, const void *, unsigned int);

#define ALIGN16(p) ((unsigned char *)(((unsigned int)(p) + 15) & ~15))

class classMODEL_BASE {
public:
    unsigned int mAttribute;        // +0x000
    unsigned char _pad_4[0x64];
    unsigned short mParts_num;      // +0x068
    unsigned char _pad_6a[0xe];
    MOD_HEAD * mpMod;               // +0x078
    MD_PARTS_WORK * mpParts;        // +0x07c
    unsigned char _pad_80[0x1a4 - 0x80];
    unsigned char mMod_type;        // +0x1a4
    unsigned char * parts_status_exec(unsigned char * pBuf);
    void set_parts_semi(unsigned int Parts_no, unsigned long Alpha, unsigned int Alpha_level);
    unsigned char * shape_move_parts_init(unsigned int parts_no, unsigned char * pBuf);

    void set_parts_prim_off(unsigned int parts_no) {
        MD_PARTS_WORK * pPw = &mpParts[parts_no];
        pPw->pParts_env->Prim &= ~0x20;
    }
    void set_parts_punch(unsigned int Parts_no, unsigned int Alpha_level) {
        MD_PARTS_WORK * pPw;
        MD_PARTS_ENV * pPe;
        MD_OBJ_GROUP_ENV ** ppGroup_env;
        MD_OBJ_GROUP_ENV * pGroup_env;
        int i;

        pPw = &mpParts[Parts_no];
        pPe = pPw->pParts_env;
        pPw->Attribute |= 2;
        pPe->Test.I64[0] = ((unsigned long)Alpha_level << 4) | 0x5000b;
        if (mMod_type == 1) {
            ppGroup_env = pPw->ppGroup_env_tbl;
            i = pPw->Group_num;
            do {
                pGroup_env = *ppGroup_env++;
                pGroup_env->Tex0.I64[0] |= 0x400000000UL;
                i--;
            } while (i > 0);
        }
    }
    void set_parts_base_color(unsigned int parts_no, int r, int g, int b) {
        mpParts[parts_no].mBase_color[0] = Vu0IntToFloat(r);
        mpParts[parts_no].mBase_color[1] = Vu0IntToFloat(g);
        mpParts[parts_no].mBase_color[2] = Vu0IntToFloat(b);
    }
    unsigned char * group_tbl_move(unsigned int parts_no, unsigned char * pBuf) {
        MD_PARTS_WORK * pPw;
        MOD_GROUP_TBL * pSrc;
        int i;

        pPw = &mpParts[parts_no];
        pPw->Attribute |= 0x80000000;
        pSrc = mpMod->Parts_tbl[parts_no].pGroup_tbl;
        i = 0;
        do {
            pPw->mpCt[i].mpGroup_tbl[0] = (MOD_GROUP_TBL *)pBuf;
            memcpy(pBuf, pSrc, sizeof(MOD_GROUP_TBL));
            pBuf += sizeof(MOD_GROUP_TBL);
            pPw->mpCt[i].mpGroup_tbl[1] = (MOD_GROUP_TBL *)pBuf;
            memcpy(pBuf, pSrc, sizeof(MOD_GROUP_TBL));
            pBuf += sizeof(MOD_GROUP_TBL);
            i++;
            pSrc++;
        } while (i < pPw->Group_num);
        return ALIGN16(pBuf);
    }
};

extern classMD_SYS DAT_004d3b70;

#define GROUP_DATA_MOVE(field) \
    group_num = pParts->Group_num; \
    group_no = 0; \
    do { \
        MOD_GROUP_TBL ** pp = pParts->mpCt[group_no].mpGroup_tbl; \
        int n; \
        pGroup_tbl = *pp; \
        n = pGroup_tbl->mEntry_num; \
        memcpy(pBuf, pGroup_tbl->field, n * 4); \
        (*pp)->field = pBuf; \
        pp++; \
        pBuf += n * 4; \
        pBuf = ALIGN16(pBuf); \
        memcpy(pBuf, (*pp)->field, n * 4); \
        (*pp)->field = pBuf; \
        pBuf += n * 4; \
        pBuf = ALIGN16(pBuf); \
        group_no++; \
    } while (group_no < group_num)

unsigned char * classMODEL_BASE::parts_status_exec(unsigned char * pBuf)
{
    MD_PARTS_WORK * pParts;
    MOD_PARTS_TBL * pParts_tbl;
    int parts_no;
    int group_no;
    int group_num;
    unsigned long Alpha;
    MOD_GROUP_TBL * pGroup_tbl;

    parts_no = mParts_num - 1;
    pParts_tbl = &mpMod->Parts_tbl[parts_no];
    pParts = &mpParts[parts_no];
    do {
        if (pParts_tbl->Color == 0) {
            pParts->Color_alpha = 1.0f;
            pParts->Color_rgb = 0x404040;
        } else {
            pParts->Color_alpha = (float)(pParts_tbl->Color >> 24) / 64.0f;
            pParts->Color_rgb = pParts_tbl->Color & 0xffffff;
        }
        if (pParts_tbl->pGroup_tbl->mpShape) {
            pParts->Shape_num = pParts_tbl->pGroup_tbl->mpShape[-2];
            pParts->Shape_data = pParts_tbl->pGroup_tbl->mpShape[-1];
        } else {
            pParts->Shape_num = 0;
            pParts->Shape_data = 0;
        }
        if (pParts_tbl->Attr & 0x400) {
            pParts->Attribute |= 0x10;
            set_parts_prim_off(parts_no);
        }
        if (pParts_tbl->Pb_alpha == 0) {
            pParts_tbl->Pb_alpha = 128;
        }
        if (pParts_tbl->Attr & 1) {
            if (pParts_tbl->Attr & 0x20) {
                Alpha = ((unsigned long)(pParts_tbl->Alpha & 0xff00) << 24) | (pParts_tbl->Alpha & 0xff);
                set_parts_semi(parts_no, Alpha, 32);
            } else {
                set_parts_semi(parts_no, 68, 32);
            }
        }
        if (pParts_tbl->Attr & 2) {
            if (pParts_tbl->Attr & 0x20) {
                set_parts_punch(parts_no, (pParts_tbl->Alpha & 0xff00) >> 8);
            } else {
                set_parts_punch(parts_no, 64);
            }
        }
        if (pParts_tbl->Attr & 0x100) {
            pParts->Attribute |= 0x40;
        }
        if (pParts_tbl->Attr & 0x40) {
            DAT_004d3b70.clut_change_entry(parts_no, pParts_tbl->Clut_a, pParts_tbl->Clut_b, pParts_tbl->Clut_c, this);
        }
        set_parts_base_color(parts_no, pParts_tbl->Base_r, pParts_tbl->Base_g, pParts_tbl->Base_b);
        if (pParts_tbl->pGroup_tbl->mpShape) {
            if (!(pParts->Attribute & 0x80000000)) {
                pBuf = group_tbl_move(parts_no, pBuf);
            }
            pBuf = shape_move_parts_init(parts_no, pBuf);
        }
        if (pParts_tbl->Attr & 0x80) {
            if (!(pParts->Attribute & 0x80000000)) {
                pBuf = group_tbl_move(parts_no, pBuf);
            }
            GROUP_DATA_MOVE(mpUv);
            DAT_004d3b70.tex_mover_entry(parts_no, pParts_tbl->Tm_a, pParts_tbl->Tm_b, pParts_tbl->pTm_seq, this);
        }
        if (pParts_tbl->Col_flag) {
            if (!(pParts->Attribute & 0x80000000)) {
                pBuf = group_tbl_move(parts_no, pBuf);
            }
            GROUP_DATA_MOVE(mpCol);
        }
        if (pParts_tbl->Attr & 8) {
            pParts->Attribute |= 4;
        }
        if (pParts_tbl->Attr & 0x10) {
            pParts->Attribute |= 0x20;
        }
        parts_no--;
        pParts_tbl--;
        pParts--;
    } while (parts_no >= 0);
    return pBuf;
}

#endif
