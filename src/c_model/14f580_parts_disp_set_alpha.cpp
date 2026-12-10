// Recovered from c_model.cpp: parts_disp_set_alpha at 0x14f580, 1416 bytes.
// group2: parts_disp_lod/all_off inlines from parts_disp_set_mid; fade step before alpha calc

#ifndef RECOVERED_PARTS_DISP_SET_ALPHA_CPP
#define RECOVERED_PARTS_DISP_SET_ALPHA_CPP

struct MOD_PARTS_TBL {
    unsigned char _pad_0[24];
    unsigned char mFlag;            // +0x18
    unsigned char _pad_19[80 - 25];
};

struct MOD_OBJINFO_TBL {
    unsigned char _pad_0[8];
    float Near;                     // +0x8
    float Wipe;                     // +0xc
    float Midd;                     // +0x10
};

struct MOD_HEAD {
    unsigned char _pad_0[8];
    MOD_OBJINFO_TBL *pObjinfo;      // +0x8
    unsigned char _pad_c[4];
    MOD_PARTS_TBL Parts_tbl[1];     // +0x10
};

struct MD_PARTS_WORK {
    unsigned char _pad_0[4];
    unsigned int Attribute;         // +0x4
    unsigned char _pad_8[0x180 - 8];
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
    unsigned char _pad_8c[4];
    float ((*mpWmat)[4])[4];        // +0x90
    unsigned char _pad_94[0x110 - 0x94];
    float mScale_inv[4];            // +0x110
    classMODEL_BASE *mpOya_model;   // +0x120
    unsigned char _pad_124[0x130 - 0x124];
    unsigned char mFade_alpha;      // +0x130
    unsigned char mDisp_status;     // +0x131
    unsigned char _pad_132[0x143 - 0x132];
    unsigned char mMid_cnt;         // +0x143
};

class classMODEL : public classMODEL_BASE {
public:
    void parts_disp_set(void);
    void parts_disp_set_alpha(float, float, float, int);
    void parts_disp_set_mid(float, float, int);
    void parts_disp_lod(unsigned int mask)
    {
        MD_PARTS_WORK *pParts = mpParts;
        MOD_PARTS_TBL *pTbl = mpMod->Parts_tbl;
        int i;
        for (i = 0; i < mParts_num; i++, pParts++, pTbl++) {
            if ((pParts->Attribute & mask) && (pTbl->mFlag & 1)) pParts->Attribute &= 0xf7ffffff;
            else pParts->Attribute |= 0x8000000;
        }
    }
    void parts_disp_all_off(void)
    {
        MD_PARTS_WORK *pParts = mpParts;
        int i;
        for (i = 0; i < mParts_num; i++, pParts++) {
            pParts->Attribute |= 0x8000000;
        }
    }
};

// Function-local static table `sw` in the original (0,1,0,1,0,1).
void classMODEL::parts_disp_set_alpha(float cam_d2, float wipe_d2, float near_d2, int flg)
{
    float fade_d2;
    unsigned char alpha_d2;

    if (flg == -1) {
        mAttribute |= 0x0a000000;
        mFade_alpha = 0;
    } else if (flg > 0) {
        mAttribute |= 0x0c000000;
        mFade_alpha = 128;
        if (flg == 2) {
            parts_disp_lod(0x1000000);
        }
    }
    fade_d2 = (wipe_d2 + near_d2) * 0.5f;
    if (cam_d2 < fade_d2) {
        if (!(mAttribute & 0x2000000)) {
            mAttribute |= 0x2000000;
            mAttribute &= 0xf3ffffff;
            parts_disp_lod(0x1000000);
        } else if (mFade_alpha) {
            parts_disp_lod(0x1000000);
        } else {
            parts_disp_all_off();
        }
        if (!(mAttribute & 0x8000000)) {
            if (mFade_alpha >= 8) {
                mAttribute |= 0x80000000;
                mFade_alpha -= 8;
                alpha_d2 = 128.0f * (cam_d2 - wipe_d2) / (fade_d2 - wipe_d2);
                if (alpha_d2 < mFade_alpha) mFade_alpha = alpha_d2;
            } else {
                mAttribute |= 0x8000000;
                mAttribute &= 0x7fffffff;
                mFade_alpha = 0;
                parts_disp_all_off();
            }
        }
    } else {
        if (!(mAttribute & 0x4000000)) {
            mAttribute |= 0x4000000;
            mAttribute &= 0xf5ffffff;
            parts_disp_lod(0x1000000);
        } else {
            parts_disp_lod(0x1000000);
        }
        if (!(mAttribute & 0x8000000)) {
            if (mFade_alpha <= 120) {
                mAttribute |= 0x80000000;
                mFade_alpha += 8;
                alpha_d2 = 128.0f * (cam_d2 - fade_d2) / (near_d2 - fade_d2);
                if (mFade_alpha < alpha_d2) mFade_alpha = alpha_d2;
            } else {
                mAttribute |= 0x8000000;
                mAttribute &= 0x7fffffff;
                mFade_alpha = 128;
            }
        }
    }
}

#endif
