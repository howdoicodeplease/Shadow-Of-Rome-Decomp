// Recovered from c_model.cpp: set_parts_disp_control at 0x14df60, 612 bytes.
// DeepSeek rewrite (a_canon), from 10 words

// classMODEL::set_parts_disp_control at 0x14df60, 612 bytes (c_model.cpp).
// Picks the display pattern of the parts (random when kind is 255), then,
// when the pattern is past the first page, points every parts tex0 at the
// texture page kind / num.

#ifndef RECOVERED_SET_PARTS_DISP_CONTROL_CPP
#define RECOVERED_SET_PARTS_DISP_CONTROL_CPP

class classTEX_HANDLE {
public:
    unsigned char _pad_0[0xd];
    unsigned char mTex_num;         // +0xd
    unsigned long get_tex0(unsigned int no, unsigned int clut);
};

struct MOD_OBJINFO_TBL {
    unsigned char _pad_0[6];
    unsigned char mDisp_num;        // +0x6
};

struct MOD_HEAD {
    unsigned char _pad_0[8];
    MOD_OBJINFO_TBL * pObjinfo;     // +0x8
};

struct GS_AD {
    unsigned long data;
    unsigned long addr;
};

struct MD_GROUP_ENV {
    GS_AD giftag;                   // +0x00
    GS_AD tex0;                     // +0x10
};

struct MOD_TEX_INFO {
    unsigned char _pad_0[2];
    unsigned char mTex_no;          // +0x2
};

struct MOD_GROUP_TBL {
    MOD_TEX_INFO * pTex;            // +0x0
    unsigned int _pad_4;
};

struct MOD_PARTS {
    unsigned char _pad_0;
    unsigned char mGroup_num;       // +0x1
    unsigned char _pad_2[0xc - 2];
    MD_GROUP_ENV ** ppGenv;         // +0xc
    unsigned char _pad_10[4];
    MOD_GROUP_TBL * pGroup;         // +0x14
    unsigned char _pad_18[384 - 0x18];
};

class classMODEL {
public:
    unsigned char _pad_0[0x68];
    unsigned short mParts_num;      // +0x68
    unsigned char _pad_6a[0x78 - 0x6a];
    MOD_HEAD * mpMod;               // +0x78
    MOD_PARTS * mpParts;            // +0x7c
    unsigned char _pad_80[0x8c - 0x80];
    classTEX_HANDLE * mpTex_handle; // +0x8c
    unsigned char _pad_90[0x12c - 0x90];
    int mParts_disp_old;            // +0x12c
    unsigned char _pad_130[2];
    unsigned char mDisp_kind;       // +0x132
    void set_parts_disp_control(unsigned char group, unsigned char id, unsigned char kind);
};

extern int DAT_004b1bf4 __attribute__((section(".sdata")));

extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

static inline void parts_tex_set(classMODEL *pModel)
{
    int parts;
    MOD_PARTS * pParts;
    int grp_num;
    int i;
    MD_GROUP_ENV ** ppGenv;
    MD_GROUP_ENV * pGenv;
    unsigned long bit;
    int ofs;

    pParts = pModel->mpParts;
    parts = pModel->mParts_num;
    do {
        ppGenv = pParts->ppGenv;
        grp_num = pParts->mGroup_num;
        i = 0;
        ofs = 0;
        do {
        pGenv = *ppGenv;
        bit = pGenv->tex0.data & 0x400000000;
        pGenv->tex0.data = bit | (pModel->mpTex_handle->get_tex0(((MOD_GROUP_TBL *)((char *)pParts->pGroup + ofs))->pTex->mTex_no, DAT_004b1bf4) & ~0x400000000);
        i++;
        ppGenv++;
        ofs += 8;
        } while (i < grp_num);
        pParts++;
    } while (--parts > 0);
}

void classMODEL::set_parts_disp_control(unsigned char group, unsigned char id, unsigned char kind)
{
    unsigned char num;
    int n;
    int k;

    num = mpMod->pObjinfo->mDisp_num;
    if (!num)
        num = 1;
    if (kind == 255) {
        unsigned int r;
        unsigned int tn = mpTex_handle->mTex_num;
        r = RAND_STEP();
        unsigned int div = num * tn;
        kind = r % div;
    }
    n = num;
    k = kind;
    if (k >= n) {
        DAT_004b1bf4 = k / n;
        parts_tex_set(this);
        parts_tex_set(this);
        kind = k % n;
    }
    mDisp_kind = kind;
    mParts_disp_old = -1;
}

#endif
