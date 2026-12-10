// Recovered from c_model.cpp: parts_disp_set at 0x150030, 2180 bytes.
// classMODEL::parts_disp_set byte-exact

// Recovered from c_model.cpp: classMODEL::parts_disp_set at 0x150030, 2180 bytes.

#ifndef RECOVERED_PARTS_DISP_SET_CPP
#define RECOVERED_PARTS_DISP_SET_CPP

class classSYSTEM {
public:
    unsigned char _pad_0[0x2c];
    unsigned int mAttr;             // +0x2c
};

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

struct PARTS_CLIP_WORK {
    unsigned char _pad_0[3];
    unsigned char Flag;             // +0x3
    float Dist;                     // +0x4
};

struct CLIP_OWNER {
    unsigned char _pad_0[0x130];
    PARTS_CLIP_WORK *pClip;         // +0x130
};

struct CAMERA {
    float Pos[4];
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

extern CAMERA Camera;
extern classSYSTEM DAT_004ea140;
extern unsigned short DAT_004be2e8;
extern unsigned int DAT_005233a4;
extern CLIP_OWNER *DAT_004c45c0;
extern float DAT_005232e0;
extern float DAT_005232ec;

void classMODEL::parts_disp_set(void)
{
    classMODEL_BASE * pModel;
    MOD_OBJINFO_TBL * pDisp;
    float * pPos;
    PARTS_CLIP_WORK * pClip;
    float cam_dist2;
    float far_dist2;
    float Pctrl_wipe_dist2;
    float Pctrl_near_dist2;
    float Pctrl_midd_dist2;
    float prj_rate2;
    bool far_model_exist_flag;
    unsigned char disp_status_bak;
    unsigned char near_clip_flag;
    float dx, dy, dz;

    pModel = mpOya_model;
    if (pModel == 0) pModel = this;
    if (pModel->mAttribute & 0x4000) pPos = pModel->mpWmat[10][3];
    else pPos = *pModel->mpCenter;

    dy = Camera.Pos[1] - pPos[1];
    dx = Camera.Pos[0] - pPos[0];
    dz = Camera.Pos[2] - pPos[2];
    cam_dist2 = pModel->mScale_inv[0] * (dx * dx) + pModel->mScale_inv[1] * (dy * dy) + pModel->mScale_inv[2] * (dz * dz);

    pDisp = pModel->mpMod->pObjinfo;
    if (pDisp == 0) pDisp = mpMod->pObjinfo;
    if (pDisp == 0) {
        Pctrl_near_dist2 = 6400.0f;
        Pctrl_wipe_dist2 = 25600.0f;
        Pctrl_midd_dist2 = 518400.0f;
    } else if (pModel->mAttribute & 0x4000) {
        if (DAT_004be2e8 != 81) {
            Pctrl_near_dist2 = pDisp->Near * pDisp->Near;
            Pctrl_wipe_dist2 = pDisp->Wipe * pDisp->Wipe;
            Pctrl_midd_dist2 = pDisp->Midd * pDisp->Midd;
        } else {
            Pctrl_near_dist2 = (60.0f + pDisp->Near) * (60.0f + pDisp->Near);
            Pctrl_wipe_dist2 = (60.0f + pDisp->Wipe) * (60.0f + pDisp->Wipe);
            Pctrl_midd_dist2 = (60.0f + pDisp->Midd) * (60.0f + pDisp->Midd);
        }
    } else {
        Pctrl_near_dist2 = (20.0f + pDisp->Near) * (20.0f + pDisp->Near);
        Pctrl_wipe_dist2 = (20.0f + pDisp->Wipe) * (20.0f + pDisp->Wipe);
        Pctrl_midd_dist2 = (20.0f + pDisp->Midd) * (20.0f + pDisp->Midd);
    }

    far_model_exist_flag = true;
    if ((pModel->mAttribute & 0x400) || (DAT_004ea140.mAttr & 0x40000000)) far_model_exist_flag = false;

    near_clip_flag = 1;
    if (pModel->mAttribute & 0x20000) near_clip_flag = 3;
    if (pModel->mAttribute & 0x40000) near_clip_flag = 2;
    if ((pModel->mAttribute & 0x800) || (DAT_004ea140.mAttr & 0x40000000)) near_clip_flag = 0;
    if ((DAT_005233a4 & 4) && !(pModel->mAttribute & 0x4000)) near_clip_flag = 0;

    far_dist2 = 1.0e8f;
    if (DAT_004c45c0 && !(DAT_004ea140.mAttr & 0x40000000)) {
        pClip = DAT_004c45c0->pClip;
        if (pClip && pClip->Flag) far_dist2 = pClip->Dist * pClip->Dist;
    }

    disp_status_bak = mDisp_status;
    prj_rate2 = DAT_005232e0 / DAT_005232ec;
    prj_rate2 = prj_rate2 * prj_rate2;
    Pctrl_midd_dist2 *= prj_rate2;
    far_dist2 *= prj_rate2;

    if (cam_dist2 < Pctrl_near_dist2 && near_clip_flag > 0) {
        mDisp_status = 0;
    } else if (cam_dist2 < Pctrl_wipe_dist2 && near_clip_flag > 1) {
        mDisp_status = 1;
    } else if (cam_dist2 > far_dist2 && !(mAttribute & 0x1000)) {
        mDisp_status = 5;
    } else if (cam_dist2 <= Pctrl_midd_dist2 || !far_model_exist_flag) {
        mDisp_status = 2;
    } else if (cam_dist2 <= Pctrl_midd_dist2 + 640000.0f) {
        mDisp_status = 3;
    } else {
        mDisp_status = 4;
    }

    if (!(mAttribute & 0x100000)) {
        mAttribute &= 0x7fffffff;
        switch (mDisp_status) {
        case 1:
            if (near_clip_flag == 2) {
                mAttribute |= 0x80000000;
                mFade_alpha = 128.0f * (cam_dist2 - Pctrl_near_dist2) / (Pctrl_wipe_dist2 - Pctrl_near_dist2);
                parts_disp_lod(0x1000000);
            } else {
                int mode;
                if (!(mAttribute & 0xe000000)) {
                    if (disp_status_bak == 0) mode = -1;
                    else if (disp_status_bak == 2) mode = 1;
                    else mode = 2;
                } else {
                    mode = 0;
                }
                parts_disp_set_alpha(cam_dist2, Pctrl_near_dist2, Pctrl_wipe_dist2, mode);
            }
            break;
        case 2:
            parts_disp_lod(0x1000000);
            break;
        case 3:
            {
                int mode;
                if (!(mAttribute & 0x70000000)) {
                    if (disp_status_bak < 3) mode = -1;
                    else mode = 1;
                } else {
                    mode = 0;
                }
                parts_disp_set_mid(cam_dist2, Pctrl_midd_dist2, mode);
            }
            break;
        case 4:
            parts_disp_lod(0x2000000);
            break;
        default:
            parts_disp_all_off();
            break;
        }
        if (mDisp_status != 1 && near_clip_flag == 3) mAttribute &= 0xf1ffffff;
        if (mDisp_status != 3) mAttribute &= 0x8fffffff;
    } else {
        mAttribute |= 0x80000000;
        switch (mDisp_status) {
        case 1:
        case 2:
            parts_disp_lod(0x1000000);
            break;
        case 3:
        case 4:
            parts_disp_lod(0x2000000);
            break;
        default:
            parts_disp_all_off();
            break;
        }
    }
}

#endif
