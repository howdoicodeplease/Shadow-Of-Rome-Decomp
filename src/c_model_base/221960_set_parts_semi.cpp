// Recovered from c_model_base.cpp: set_parts_semi at 0x221960, 272 bytes.
// OpenCode recovery, verified and registered by group 1

// Recovered from c_model_base.cpp: set_parts_semi at 0x221960, 272 bytes.
// Sets the part's semi-transparent flags on its parts-env and group-env blocks.
// Verified byte-exact (0 words, 272/272 bytes) 2026-12-05. Not registered.
// Attribute test is 0x200000; group-env Tex0 clears bit 34 (0xFFFFFFFBFFFFFFFF).

#ifndef RECOVERED_SET_PARTS_SEMI_CPP
#define RECOVERED_SET_PARTS_SEMI_CPP

class QWORD {
public:
    unsigned long I64[2];
};

struct MD_PARTS_ENV {
    QWORD Gif_tag;                  // +0x00
    QWORD Test;                     // +0x10
    QWORD Alpha;                    // +0x20
    QWORD Prim;                     // +0x30
};

struct MD_OBJ_GROUP_ENV {
    QWORD Gif_tag;                  // +0x00
    QWORD Tex0;                     // +0x10
    QWORD Tex1;                     // +0x20
};

struct MOD_PARTS_TBL {
    unsigned char _pad_0[0x3b];
    unsigned char Pb_alpha;         // +0x3b
    unsigned char _pad_3c[0x50 - 0x3c];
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
    MD_PARTS_ENV *pParts_env;       // +0x08
    MD_OBJ_GROUP_ENV **ppGroup_env_tbl; // +0x0c
    unsigned char _pad_10[0xe0 - 0x10];
    unsigned int alpha;             // +0xe0
    unsigned char _pad_e4[0x180 - 0xe4];
};

class classMODEL_BASE {
public:
    unsigned int mAttribute;        // +0x000
    unsigned char _pad_4[0x74];
    MOD_HEAD *mpMod;                // +0x078
    MD_PARTS_WORK *mpParts;        // +0x07c
    unsigned char _pad_80[0x1a4 - 0x80];
    unsigned char mMod_type;        // +0x1a4
    void set_parts_semi(unsigned int Parts_no, unsigned long Alpha,
                        unsigned int Alpha_level);
};

void classMODEL_BASE::set_parts_semi(unsigned int Parts_no,
                                     unsigned long Alpha,
                                     unsigned int Alpha_level)
{
    MOD_PARTS_TBL * pPt;
    MD_PARTS_WORK * pPw;
    MD_PARTS_ENV * pPe;
    MD_OBJ_GROUP_ENV ** ppGroup_env;
    MD_OBJ_GROUP_ENV * pGroup_env;
    int i;

    pPt = &mpMod->Parts_tbl[Parts_no];
    pPw = &mpParts[Parts_no];

    pPe = pPw->pParts_env;
    pPw->Attribute |= 1;
    pPw->alpha = pPt->Pb_alpha;

    pPe->Alpha.I64[0] = Alpha;
    *(unsigned int *)((char *)pPe + 0x30) |= 0x40;
    pPe->Test.I64[0] = ((unsigned long)Alpha_level << 4) | 0x5300b;

    if (mAttribute & 0x200000) {
        ppGroup_env = pPw->ppGroup_env_tbl;
        i = pPw->Group_num;
        do {
            pGroup_env = *ppGroup_env++;
            pGroup_env->Tex0.I64[0] &= 0xfffffffbffffffffUL;
            i--;
        } while (i > 0);
    }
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

#endif
