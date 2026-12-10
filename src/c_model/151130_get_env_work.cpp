// Recovered from c_model.cpp: get_env_work at 0x151130, 1096 bytes.
// group2: do-while group loops, tex0 via GS_AD pointer, fog/tex/clut locals

#ifndef RECOVERED_GET_ENV_WORK_CPP
#define RECOVERED_GET_ENV_WORK_CPP

class classTEX_HANDLE {
public:
    unsigned long get_tex0(unsigned int no, unsigned int clut);
};

struct GS_AD {
    unsigned long data;
    unsigned long addr;
};

struct MD_OBJ_GROUP_ENV {
    GS_AD giftag;                   // +0x00
    GS_AD tex0;                     // +0x10
    GS_AD tex1;                     // +0x20
};

struct MD_PARTS_ENV {
    GS_AD giftag;                   // +0x00
    GS_AD alpha;                    // +0x10
    GS_AD test;                     // +0x20
    GS_AD zbuf;                     // +0x30
};

struct MD_OBJ_GROUP_ENV_PLUS {
    unsigned char _pad_0[0xe0];
};

struct MOD_GROUP_TBL {
    unsigned char m0;
    unsigned char m1;
    unsigned char mTex_no;          // +0x2
    unsigned char mClut;            // +0x3
};

struct MOD_GROUP_ENTRY {
    MOD_GROUP_TBL *pGroup_tbl;      // +0x0
    unsigned int m4;
};

struct MOD_PARTS_TBL {
    unsigned char _pad_0[0x18];
    unsigned char mAlpha;           // +0x18
    unsigned char _pad_19[0x3];
    unsigned int mAttr;             // +0x1c
    unsigned char _pad_20[0x4];
    unsigned char mGroup_num;       // +0x24
    unsigned char mClut;            // +0x25
    unsigned char _pad_26[0x14];
    unsigned char mFog;             // +0x3a
    unsigned char _pad_3b[0x15];
};

struct MD_PARTS_WORK {
    unsigned char m0;               // +0x0
    unsigned char mGroup_num;       // +0x1
    unsigned char _pad_2[0x2];
    unsigned int mFlag;             // +0x4
    MD_PARTS_ENV *pPenv;            // +0x8
    unsigned int *pGroup_env_tbl;   // +0xc
    unsigned int m10;               // +0x10
    MOD_GROUP_ENTRY *pGroup;        // +0x14
    unsigned char _pad_18[0x8];
    unsigned int m20;               // +0x20
    unsigned int *pGroup_env_p_tbl[2]; // +0x24
    unsigned char _pad_2c[0x54];
    MOD_PARTS_TBL *pParts_tbl;      // +0x80
    unsigned char _pad_84[0x2];
    unsigned char mId;              // +0x86
    unsigned char _pad_87[0x9];
    MD_PARTS_ENV penv;              // +0x90
    unsigned int md0;               // +0xd0
    unsigned int md4;               // +0xd4
    unsigned int md8;               // +0xd8
    unsigned int mdc;               // +0xdc
    unsigned int me0;               // +0xe0
    unsigned int me4;               // +0xe4
    unsigned int me8;               // +0xe8
    unsigned int mec;               // +0xec
    float mf0;                      // +0xf0
    float mf4;                      // +0xf4
    float mf8;                      // +0xf8
    unsigned int mfc;               // +0xfc
    unsigned char _pad_100[0x80];
};

struct MOD_DATA {
    unsigned char _pad_0[0x10];
    MOD_PARTS_TBL parts_tbl[1];     // +0x10
};

class classMODEL {
public:
    unsigned char _pad_0[0x68];
    unsigned short mParts_num;      // +0x68
    unsigned char _pad_6a[0xe];
    MOD_DATA *mpMod;                // +0x78
    MD_PARTS_WORK *mpParts_work;    // +0x7c
    unsigned char _pad_80[0xc];
    classTEX_HANDLE *mpTex;         // +0x8c

    unsigned char *get_env_work(unsigned char *pBuf);
    void set_group_env_plus_def(MD_OBJ_GROUP_ENV_PLUS *pGenv_p, MD_OBJ_GROUP_ENV *pGenv, MD_PARTS_ENV *pPenv, MOD_PARTS_TBL *pParts_tbl);
};

#define ALIGN16(p) ((p) += (((unsigned int)(p) & 15) ? 16 - ((unsigned int)(p) & 15) : 0))

unsigned char *classMODEL::get_env_work(unsigned char *pBuf)
{
    MD_PARTS_WORK *pParts;
    MOD_PARTS_TBL *pParts_tbl;
    MOD_PARTS_TBL *pParts_tbl_end;
    unsigned int group_no;
    unsigned int group_num;
    unsigned int *pGroup_env_tbl;
    MOD_GROUP_TBL *pGroup_tbl;
    unsigned int *pGroup_env_p_tbl;
    int wb_id;
    MD_OBJ_GROUP_ENV *pGenv;
    GS_AD *pTex0;
    unsigned int fog;
    unsigned int tex_no;
    unsigned int clut;

    pParts = mpParts_work;
    pParts_tbl = mpMod->parts_tbl;
    pParts_tbl_end = pParts_tbl + mParts_num;
    do {
        pParts->m0 = 1;
        pParts->mFlag = 0;
        pParts->m10 = 0;
        group_num = pParts_tbl->mGroup_num;
        pParts->mGroup_num = group_num;
        pParts->pGroup_env_tbl = (unsigned int *)pBuf;
        pParts->pParts_tbl = pParts_tbl;
        pParts->m20 = 0;
        pGroup_env_tbl = (unsigned int *)pBuf;
        if (pParts_tbl->mAttr & 8) pParts->mFlag |= 4;
        if (pParts_tbl->mAttr & 4) pParts->mFlag |= 8;
        if (pParts_tbl->mAttr & 2) pParts->mFlag |= 2;
        if (pParts_tbl->mAttr & 0x4000) pParts->mFlag |= 0x20000;
        if (pParts_tbl->mAttr & 0x2000) {
            pParts->mFlag &= 0xff000000;
            pParts->mFlag |= 0x4000;
        }
        if (pParts_tbl->mAlpha == 128) pParts->mFlag |= 0x8000000;
        pBuf += group_num * 4;
        ALIGN16(pBuf);
        pParts->pPenv = &pParts->penv;
        pParts->penv.giftag.data = 0x1000000000008003;
        pParts->penv.giftag.addr = 0xe;
        pParts->penv.alpha.data = 0x5020a;
        pParts->penv.alpha.addr = 0x47;
        pParts->penv.test.data = 0x44;
        pParts->penv.test.addr = 0x42;
        pParts->penv.zbuf.data = 0x3c;
        pParts->penv.zbuf.addr = 0;
        pParts->md0 = 0x1000404;
        pParts->md4 = 0x20000000;
        pParts->md8 = 0xffffffcf;
        pParts->mdc = 0x700103ee;
        if (pParts == mpParts_work) {
            pParts->mId = ((((unsigned int)pParts >> 12) ^ ((unsigned int)pParts >> 4)) % 59 + 60) | 0x80;
        } else {
            pParts->mId = mpParts_work->mId;
        }
        if ((fog = pParts_tbl->mFog)) {
            pParts->me0 = (fog + 247) | 0x80;
        } else {
            pParts->me0 = pParts->mId;
        }
        pParts->me4 = 0x20000000;
        pParts->me8 = 0;
        pParts->mec = 0x6c0103ef;
        pParts->mf0 = 128.0f;
        pParts->mf4 = 128.0f;
        pParts->mf8 = 128.0f;
        pParts->mfc = 0xff0;
        group_no = 0;
        do {
            pGroup_tbl = pParts->pGroup[group_no].pGroup_tbl;
            pGenv = (MD_OBJ_GROUP_ENV *)pBuf;
            *pGroup_env_tbl++ = (unsigned int)pGenv;
            clut = pGroup_tbl->mClut;
            tex_no = pGroup_tbl->mTex_no;
            pGenv->giftag.data = 0x1000000000008002;
            pGenv->giftag.addr = 0xe;
            pTex0 = &pGenv->tex0;
            pTex0->data = mpTex->get_tex0(tex_no, clut);
            pGenv->tex0.addr = 6;
            pGenv->tex1.data = 0xc800000360;
            pGenv->tex1.addr = 0x14;
            if (!(pParts_tbl->mAttr & 0x4003)) pTex0->data &= ~0x400000000;
            pBuf += sizeof(MD_OBJ_GROUP_ENV);
        } while (++group_no < group_num);
        if (pParts->mFlag & 0x20000) {
            for (wb_id = 0; wb_id < 2; wb_id++) {
                pParts->pGroup_env_p_tbl[wb_id] = (unsigned int *)pBuf;
                pGroup_env_p_tbl = (unsigned int *)pBuf;
                pBuf += group_num * 4;
                ALIGN16(pBuf);
                pGroup_env_tbl = pParts->pGroup_env_tbl;
                group_no = 0;
                do {
                    *pGroup_env_p_tbl++ = (unsigned int)pBuf;
                    set_group_env_plus_def((MD_OBJ_GROUP_ENV_PLUS *)pBuf, (MD_OBJ_GROUP_ENV *)*pGroup_env_tbl, pParts->pPenv, pParts_tbl);
                    group_no++;
                    pBuf += sizeof(MD_OBJ_GROUP_ENV_PLUS);
                    pGroup_env_tbl++;
                } while (group_no < group_num);
            }
        }
        pParts_tbl++;
        pParts++;
    } while (pParts_tbl < pParts_tbl_end);
    return pBuf;
}

#endif
