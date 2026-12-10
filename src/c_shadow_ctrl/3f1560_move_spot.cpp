// Recovered from c_shadow_ctrl.cpp: move_spot at 0x3f1560, 2692 bytes.
// classSHADOW_CTRL::move_spot byte-exact

#ifndef RECOVERED_MOVE_SPOT_CPP
#define RECOVERED_MOVE_SPOT_CPP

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
class LIGHT_POINT : public LIGHT_HDR {
public:
    float falloff;
    float start;
    float end;
    float scale;
    float pos[4];
    float dir_work[4];
};
class LIGHT_SPOT : public LIGHT_HDR {
public:
    float falloff;
    float start;
    float end;
    float scale;
    float pos[4];
    float dir[4];
    float dir_work[4];
    float afalloff;
    float astart;
    float aend;
    float adot;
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
    void move_spot(LIGHT_SPOT *pl);
};

extern classLIGHT Light;
extern classGAME_TASK Game;
extern unsigned char DAT_00564980[];
extern "C" float Vu0_vector_length(float *);

extern "C" SHADOW_MODEL_HDR *entry(classSHADOW *, unsigned int, classMODEL *, classMODEL *);

void classSHADOW_CTRL::move_spot(LIGHT_SPOT *pl)
{
    LIGHT_SHADOW_INFO *psi;
    unsigned int num;
    sceVu0FVECTOR light_dir;

    psi = Light.get_shadow_info(pl->shadow_no);
    num = mCtrl_pt;
    switch (psi->type) {
    case 1: {
        unsigned int j;
        SHADOW_CTRL_TEMP *pTp;
        float dist;
        float a;
        float rate;
        SHADOW_MODEL_PANEL *pm;
        for (j = 0; j < num; j++) {
            pTp = &mTemp[j];
            if (pTp->pMod_ref == 0 && (pTp->group & pl->group)) {
                sceVu0SubVector(light_dir, pl->pos, pTp->pos);
                dist = Vu0_vector_length(light_dir);
                if (dist <= pl->end) {
                    sceVu0Normalize(light_dir, light_dir);
                    a = sceVu0InnerProduct(light_dir, pl->dir);
                    if (!(a < pl->aend)) {
                    dist -= pl->start;
                    if (dist <= 0.0f) {
                        rate = 1.0f;
                    } else {
                        rate = 1.0f - dist * pl->falloff;
                    }
                    if (a < pl->astart) {
                        rate *= 1.0f - pl->afalloff * (a - pl->astart);
                    }
                    pm = (SHADOW_MODEL_PANEL *)entry((classSHADOW *)DAT_00564980, 1, pTp->pMod, pTp->pMod_ref);
                    if (pm) {
                        Vu0CopyVector(pm->light_dir, light_dir);
                        Vu0CopyVectorMoveW(pm->plane, pTp->plane);
                        pm->alpha = pTp->pMod->mCover_rate * (psi->alpha * rate);
                        pm->thickness = 1.0f;
                    }
                    }
                }
            }
        }
        break;
    }
    case 2: {
        unsigned int i;
        unsigned int k;
        MOD_SCRINFO_TBL *pscr_info;
        MOD_SHADOWPLANE_TBL *ptbl;
        unsigned int i2;
        MOD_SHADOWPLANE *psp;
        unsigned int j;
        SHADOW_CTRL_TEMP *pTp;
        float rad;
        float dist;
        float a;
        float rate;
        SHADOW_MODEL_PLANNER *pm;

        for (i = 0; i < num; i++) {
            mTemp[i].cancel = 0;
        }
        for (k = 0; k < Game.mScr_num; k++) {
            pscr_info = (MOD_SCRINFO_TBL *)Game.mSw[k].mpMod->pDisp_head;
            if ((unsigned int)pscr_info < 255) continue;
            ptbl = pscr_info->pShadow_plane_tbl;
            if (ptbl == 0) continue;
            for (i2 = 0; i2 < ptbl->Plane_num; i2++) {
                psp = &ptbl->Plane[i2];
                for (j = 0; j < num; j++) {
                    pTp = &mTemp[j];
                    if (!(pTp->group & pl->group)) continue;
                    if (pTp->cancel & psp->Group) continue;
                    rad = 50.0f;
                    if (pTp->pos[0] + rad < psp->Box_min[0]) continue;
                    if (!(pTp->pos[0] - rad <= psp->Box_max[0])) continue;
                    if (pTp->pos[2] + rad < psp->Box_min[2]) continue;
                    if (!(pTp->pos[2] - rad <= psp->Box_max[2])) continue;
                    if (pTp->pos[1] + rad < psp->Box_min[1]) continue;
                    sceVu0SubVector(light_dir, pl->pos, pTp->pos);
                    dist = Vu0_vector_length(light_dir);
                    if (!(dist <= pl->end)) continue;
                    sceVu0Normalize(light_dir, light_dir);
                    a = sceVu0InnerProduct(light_dir, pl->dir);
                    if (a < pl->aend) continue;
                    dist -= pl->start;
                    if (dist <= 0.0f) {
                        rate = 1.0f;
                    } else {
                        rate = 1.0f - dist * pl->falloff;
                    }
                    if (a < pl->astart) {
                        rate *= 1.0f - pl->afalloff * (a - pl->astart);
                    }
                    pTp->cancel |= psp->Group_cancel;
                    pm = (SHADOW_MODEL_PLANNER *)entry((classSHADOW *)DAT_00564980, 2, pTp->pMod, pTp->pMod_ref);
                    if (pm) {
                        Vu0CopyVectorMoveW(pm->light_dir, light_dir);
                        Vu0CopyVectorMoveW(pm->plane, psp->Plane);
                        pm->alpha = psi->alpha;
                        pm->id = psp->Id;
                        pm->attr = psp->Attr;
                        pm->uid = (k << 24) | (i2 << 16) | j;
                    }
                }
            }
        }
        break;
    }
    case 3: {
        unsigned int j;
        SHADOW_CTRL_TEMP *pTp;
        float dist;
        float a;
        float rate;
        SHADOW_MODEL_PROJECTION *pm;
        for (j = 0; j < num; j++) {
            pTp = &mTemp[j];
            if (pTp->group & pl->group) {
                sceVu0SubVector(light_dir, pl->pos, pTp->pos);
                dist = Vu0_vector_length(light_dir);
                if (dist <= pl->end) {
                    sceVu0Normalize(light_dir, light_dir);
                    a = sceVu0InnerProduct(light_dir, pl->dir);
                    if (!(a < pl->aend)) {
                    dist -= pl->start;
                    if (dist <= 0.0f) {
                        rate = 1.0f;
                    } else {
                        rate = 1.0f - dist * pl->falloff;
                    }
                    if (a < pl->astart) {
                        rate *= 1.0f - pl->afalloff * (a - pl->astart);
                    }
                    pm = (SHADOW_MODEL_PROJECTION *)entry((classSHADOW *)DAT_00564980, 3, pTp->pMod, pTp->pMod_ref);
                    if (pm) {
                        Vu0CopyVectorMoveW(pm->light_pos, light_dir);
                        pm->light_type = 1;
                        pm->alpha = pTp->pMod->mCover_rate * (psi->alpha * rate);
                        pm->jitter = psi->jitter;
                        pm->resolution = psi->resolution;
                    }
                    }
                }
            }
        }
        break;
    }
    case 4: {
        unsigned int j;
        SHADOW_CTRL_TEMP *pTp;
        float dist;
        float a;
        float rate;
        SHADOW_MODEL_DEPTHMAP *pm;
        for (j = 0; j < num; j++) {
            pTp = &mTemp[j];
            if (pTp->group & pl->group) {
                sceVu0SubVector(light_dir, pl->pos, pTp->pos);
                dist = Vu0_vector_length(light_dir);
                if (dist <= pl->end) {
                    sceVu0Normalize(light_dir, light_dir);
                    a = sceVu0InnerProduct(light_dir, pl->dir);
                    if (!(a < pl->aend)) {
                    dist -= pl->start;
                    if (dist <= 0.0f) {
                        rate = 1.0f;
                    } else {
                        rate = 1.0f - dist * pl->falloff;
                    }
                    if (a < pl->astart) {
                        rate *= 1.0f - pl->afalloff * (a - pl->astart);
                    }
                    pm = (SHADOW_MODEL_DEPTHMAP *)entry((classSHADOW *)DAT_00564980, 4, pTp->pMod, pTp->pMod_ref);
                    if (pm) {
                        Vu0CopyVectorMoveW(pm->light_pos, pTp->pos);
                        pm->light_type = 0;
                        pm->alpha = pTp->pMod->mCover_rate * (psi->alpha * rate);
                        pm->jitter = psi->jitter;
                        pm->resolution = psi->resolution;
                    }
                    }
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
