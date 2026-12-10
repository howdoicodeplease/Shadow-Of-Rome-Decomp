// Recovered from c_shadow_ctrl.cpp: move_infinite at 0x3f2940, 2148 bytes.
// classSHADOW_CTRL::move_infinite byte-exact

#ifndef RECOVERED_MOVE_INFINITE_CPP
#define RECOVERED_MOVE_INFINITE_CPP

#include "include/vu0.h"

class classMODEL {
public:
    unsigned char _p0[0x44];
    float mPos_y;
    unsigned char _p1[0x144 - 0x48];
    float mCover_rate;
};

class LIGHT_HDR {
public:
    unsigned char id_lo : 3;
    unsigned char group : 5;
    unsigned char attr;
    unsigned char color_no;
    unsigned char shadow_no;
    unsigned int pri;
    unsigned int color;
    float intensity;
};
class LIGHT_INFINITE : public LIGHT_HDR {
public:
    float dir[4];
};
class LIGHT_SHADOW_INFO {
public:
    unsigned char type;
    unsigned char alpha;
    unsigned char jitter;
    unsigned char resolution;
};
class LIGHT_SHADOW {
public:
    unsigned int num;
    LIGHT_SHADOW_INFO info[1];
};
class LIGHT_DATA_HDR {
public:
    unsigned int magic;
    unsigned short version;
    unsigned short reserved;
    void *pArea;
    void *pAnm;
    LIGHT_SHADOW *pShadow;
};
class classLIGHT {
public:
    unsigned char _p[0xc84];
    LIGHT_DATA_HDR *mpData;
    LIGHT_SHADOW_INFO *get_shadow_info(unsigned char no)
    {
        if (mpData) return &mpData->pShadow->info[no];
        return 0;
    }
};
class MOD_SHADOWPLANE {
public:
    float Plane[4];
    float Box_min[4];
    float Box_max[4];
    unsigned short Group;
    unsigned short Group_cancel;
    unsigned short Attr;
    unsigned char Id;
    unsigned char reserved[9];
};
class MOD_SHADOWPLANE_TBL {
public:
    unsigned int Version;
    unsigned int Plane_num;
    unsigned int reserved[2];
    MOD_SHADOWPLANE Plane[1];
};
class MOD_SCRINFO_TBL {
public:
    unsigned int Magic;
    unsigned short Version;
    unsigned short Kind_num;
    MOD_SHADOWPLANE_TBL *pShadow_plane_tbl;
    unsigned int Reserved[3];
};
class MOD_HEAD {
public:
    unsigned short Parts_num;
    unsigned short Jnt_num;
    unsigned char Tex_num;
    unsigned char Status;
    unsigned char Format_ver;
    unsigned char dummy;
    void *pDisp_head;
};
class classSCR {
public:
    unsigned char _p0[0x88];
    MOD_HEAD *mpMod;
    unsigned char _p1[8736 - 0x8c];
};
class classGAME_TASK {
public:
    unsigned char _p0[9];
    unsigned char mScr_num;
    unsigned char _p1[6];
    classSCR mSw[2];
};
class SHADOW_CTRL_TEMP {
public:
    float pos[4];
    float bpos[4];
    float plane[4];
    unsigned short cancel;
    unsigned char group;
    unsigned char reserved;
    float rad;
    classMODEL *pMod;
    classMODEL *pMod_ref;
};
class SHADOW_MODEL_HDR {
public:
    unsigned int type;
    classMODEL *pModel;
    classMODEL *pParent_model;
    unsigned int reserved;
};
class SHADOW_MODEL_DEPTHMAP : public SHADOW_MODEL_HDR {
public:
    unsigned char resolution;
    unsigned char jitter;
    unsigned char alpha;
    unsigned char light_type;
    unsigned char _pad1_12[12];
    float light_pos[4];
};
class SHADOW_MODEL_PANEL : public SHADOW_MODEL_HDR {
public:
    float light_dir[4];
    float plane[4];
    float thickness;
    unsigned char alpha;
    unsigned char _pad2_11[11];
};
class SHADOW_MODEL_PLANNER : public SHADOW_MODEL_HDR {
public:
    float light_dir[4];
    float plane[4];
    unsigned short attr;
    unsigned char id;
    unsigned char alpha;
    unsigned int uid;
    unsigned char _pad3_8[8];
};
class SHADOW_MODEL_PROJECTION : public SHADOW_MODEL_HDR {
public:
    unsigned char resolution;
    unsigned char jitter;
    unsigned char alpha;
    unsigned char light_type;
    unsigned char _pad4_12[12];
    float light_pos[4];
};
class SHADOW_MODEL_REFLECT : public SHADOW_MODEL_HDR {
public:
    float height;
};
class classSHADOW;
class SHADOW_CTRL_WORK {
public:
    unsigned char _pad6_4[4];
    void *pCore;
};
class classSHADOW_CTRL {
public:
    SHADOW_CTRL_WORK mCtrl[128];
    SHADOW_CTRL_TEMP *mTemp;
    int mCtrl_pt;
    void move_infinite(LIGHT_INFINITE *pl);
};

extern classLIGHT Light;
extern classGAME_TASK Game;
extern unsigned char DAT_00564980[];
extern sceVu0FVECTOR DAT_00494050 __attribute__((section(".data")));
extern float DAT_004d39b0[4][4];
extern float DAT_004d3ab0[4][4];

extern "C" SHADOW_MODEL_HDR *entry(classSHADOW *, unsigned int, classMODEL *, classMODEL *);

void classSHADOW_CTRL::move_infinite(LIGHT_INFINITE *pl)
{
    LIGHT_SHADOW_INFO *psi;
    sceVu0FVECTOR light_dir;
    unsigned int num;

    psi = Light.get_shadow_info(pl->shadow_no);
    sceVu0ScaleVector(light_dir, pl->dir, -1.0f);
    num = mCtrl_pt;
    switch (psi->type) {
    case 1: {
        unsigned int j;
        SHADOW_CTRL_TEMP *pTp;
        SHADOW_MODEL_PANEL *pm;
        for (j = 0; j < num; j++) {
            pTp = &mTemp[j];
            if ((pTp->group & pl->group) && pTp->pMod_ref == 0) {
                pm = (SHADOW_MODEL_PANEL *)entry((classSHADOW *)DAT_00564980, 1, pTp->pMod, pTp->pMod_ref);
                if (pm) {
                    Vu0CopyVector(pm->light_dir, light_dir);
                    Vu0CopyVectorMoveW(pm->plane, pTp->plane);
                    pm->alpha = psi->alpha * pTp->pMod->mCover_rate;
                    pm->thickness = 1.0f;
                }
            }
        }
        break;
    }
    case 2: {
        sceVu0FVECTOR eye_vec = { 0.0f, 0.0f, -1.0f, 0.0f };
        sceVu0FMATRIX vw;
        unsigned int k;
        MOD_SCRINFO_TBL *pscr_info;
        MOD_SHADOWPLANE_TBL *ptbl;
        unsigned int i;
        MOD_SHADOWPLANE *psp;
        sceVu0FVECTOR plane_vec;
        float d;
        float rhd;
        unsigned int j;
        SHADOW_CTRL_TEMP *pTp;
        sceVu0FVECTOR cpos;
        float t;
        float rad;
        sceVu0FVECTOR eye_vec2;
        SHADOW_MODEL_PLANNER *pm;

        sceVu0InversMatrix(vw, DAT_004d39b0);
        sceVu0ApplyMatrix(eye_vec, vw, eye_vec);
        for (k = 0; k < Game.mScr_num; k++) {
            pscr_info = (MOD_SCRINFO_TBL *)Game.mSw[k].mpMod->pDisp_head;
            if ((unsigned int)pscr_info < 255) continue;
            ptbl = pscr_info->pShadow_plane_tbl;
            if (ptbl == 0) continue;
            for (i = 0; i < ptbl->Plane_num; i++) {
                psp = &ptbl->Plane[i];
                Vu0CopyVectorMoveW(plane_vec, psp->Plane);
                plane_vec[3] = 0.0f;
                sceVu0ApplyMatrix(plane_vec, DAT_004d39b0, plane_vec);
                sceVu0Normalize(plane_vec, plane_vec);
                d = sceVu0InnerProduct(psp->Plane, light_dir);
                if (d == 0.0f) continue;
                rhd = 1.0f / d;
                for (j = 0; j < num; j++) {
                    pTp = &mTemp[j];
                    if (!(pTp->group & pl->group)) continue;
                    if (pTp->cancel & psp->Group) continue;
                    t = sceVu0InnerProduct(pTp->pos, psp->Plane);
                    sceVu0ScaleVector(cpos, light_dir, rhd * -(psp->Plane[3] + t));
                    sceVu0AddVector(cpos, cpos, pTp->pos);
                    cpos[3] = pTp->rad;
                    rad = 0.7f * pTp->rad;
                    if (!(cpos[1] - 4.0f <= pTp->pos[1])) continue;
                    if (cpos[0] + rad < psp->Box_min[0]) continue;
                    if (!(cpos[0] - rad <= psp->Box_max[0])) continue;
                    if (cpos[2] + rad < psp->Box_min[2]) continue;
                    if (!(cpos[2] - rad <= psp->Box_max[2])) continue;
                    if (4.0f + pTp->pos[1] < psp->Box_min[1]) continue;
                    pTp->cancel |= psp->Group_cancel;
                    if (Vu0ViewClipFlag(DAT_004d3ab0, cpos) & 0xf0) continue;
                    cpos[3] = 1.0f;
                    sceVu0ApplyMatrix(eye_vec2, DAT_004d39b0, cpos);
                    sceVu0Normalize(eye_vec2, eye_vec2);
                    if (!(sceVu0InnerProduct(eye_vec2, plane_vec) <= 0.0f)) continue;
                    pm = (SHADOW_MODEL_PLANNER *)entry((classSHADOW *)DAT_00564980, 2, pTp->pMod, pTp->pMod_ref);
                    if (pm) {
                        Vu0CopyVectorMoveW(pm->light_dir, light_dir);
                        Vu0CopyVectorMoveW(pm->plane, psp->Plane);
                        pm->alpha = psi->alpha;
                        pm->id = psp->Id;
                        pm->attr = psp->Attr;
                        pm->uid = (k << 16) | i;
                    }
                }
            }
        }
        break;
    }
    case 3: {
        unsigned int j;
        SHADOW_CTRL_TEMP *pTp;
        SHADOW_MODEL_PROJECTION *pm;
        for (j = 0; j < num; j++) {
            pTp = &mTemp[j];
            if (pTp->group & pl->group) {
                pm = (SHADOW_MODEL_PROJECTION *)entry((classSHADOW *)DAT_00564980, 3, pTp->pMod, pTp->pMod_ref);
                if (pm) {
                    Vu0CopyVectorMoveW(pm->light_pos, light_dir);
                    pm->light_type = 1;
                    pm->alpha = psi->alpha;
                    pm->jitter = psi->jitter;
                    pm->resolution = psi->resolution;
                }
            }
        }
        break;
    }
    case 4: {
        unsigned int j;
        SHADOW_CTRL_TEMP *pTp;
        SHADOW_MODEL_DEPTHMAP *pm;
        for (j = 0; j < num; j++) {
            pTp = &mTemp[j];
            if (pTp->group & pl->group) {
                pm = (SHADOW_MODEL_DEPTHMAP *)entry((classSHADOW *)DAT_00564980, 4, pTp->pMod, pTp->pMod_ref);
                if (pm) {
                    Vu0CopyVectorMoveW(pm->light_pos, light_dir);
                    pm->light_type = 1;
                    pm->alpha = psi->alpha;
                    pm->jitter = psi->jitter;
                    pm->resolution = psi->resolution;
                }
            }
        }
        break;
    }
    case 6: {
        unsigned int k;
        MOD_SCRINFO_TBL *pscr_info;
        MOD_SHADOWPLANE_TBL *ptbl;
        unsigned int i;
        MOD_SHADOWPLANE *psp;
        unsigned int j;
        SHADOW_CTRL_TEMP *pTp;
        SHADOW_MODEL_REFLECT *pm;
        for (k = 0; k < Game.mScr_num; k++) {
            pscr_info = (MOD_SCRINFO_TBL *)Game.mSw[k].mpMod->pDisp_head;
            if ((unsigned int)pscr_info < 255) continue;
            ptbl = pscr_info->pShadow_plane_tbl;
            if (ptbl == 0) continue;
            for (i = 0; i < ptbl->Plane_num; i++) {
                psp = &ptbl->Plane[i];
                for (j = 0; j < num; j++) {
                    pTp = &mTemp[j];
                    if (!(psp->Group & 1)) continue;
                    if (pTp->pos[0] + pTp->rad < psp->Box_min[0]) continue;
                    if (!(pTp->pos[0] - pTp->rad <= psp->Box_max[0])) continue;
                    if (pTp->pos[2] + pTp->rad < psp->Box_min[2]) continue;
                    if (!(pTp->pos[2] - pTp->rad <= psp->Box_max[2])) continue;
                    if (10.0f + pTp->pMod->mPos_y < psp->Box_min[1]) continue;
                    pm = (SHADOW_MODEL_REFLECT *)entry((classSHADOW *)DAT_00564980, 6, pTp->pMod, pTp->pMod_ref);
                    if (pm) {
                        pm->height = -psp->Plane[3];
                    }
                }
            }
        }
        break;
    }
    }
}

#endif
