// Recovered from c_shadow_ctrl.cpp: move at 0x3f31b0, 2268 bytes.
// classSHADOW_CTRL::move byte-exact

#ifndef RECOVERED_MOVE_CPP
#define RECOVERED_MOVE_CPP

#include "include/vu0.h"

class classMODEL {
public:
    unsigned char _p0[0x40];
    float mPos[4];
    unsigned char _p1[0x84 - 0x50];
    float mCenter_r;
    float (*mpCenter)[4];
    unsigned char _p2[4];
    float ((*mpWmat)[4])[4];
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
class LIGHT_POINT;
class LIGHT_SPOT;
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
class LIGHT_LIST {
public:
    unsigned int num;
    LIGHT_HDR *(pLight[32]);
};
class classLIGHT {
public:
    unsigned char _p[0xc84];
    LIGHT_DATA_HDR *mpData;
    LIGHT_LIST mShadow;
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
class classACTOR {
public:
    unsigned char _p0[32];
    unsigned long mFlag;
    unsigned char _p1[80 - 40];
    classMODEL mModel;
    unsigned char _p2[1224 - 80 - sizeof(classMODEL)];
    signed char mFloor_check;
    unsigned char _p3[1424 - 1225];
    float mPlane[4];
};
class classWEAPON {
public:
    unsigned char _p0[80];
    classMODEL mModel;
    unsigned char _p1[900 - 80 - sizeof(classMODEL)];
    classACTOR *mpOwner;
    unsigned char _p2[1256 - 904];
    unsigned long mAttr;
    unsigned char _p3[1312 - 1264];
    float mPlane[4];
};
class SHADOW_CTRL_WORK {
public:
    unsigned int type;
    void *pCore;
};
class classSHADOW_CTRL {
public:
    SHADOW_CTRL_WORK mCtrl[128];
    SHADOW_CTRL_TEMP *mTemp;
    int mCtrl_pt;
    void move_infinite(LIGHT_INFINITE *pl);
    void move_point(LIGHT_POINT *pl);
    void move_spot(LIGHT_SPOT *pl);
    void move();
};

extern classLIGHT Light;
extern classGAME_TASK Game;
extern unsigned char DAT_00564980[];
extern unsigned char DAT_004bd8c0[];
extern "C" int floor_check_pos(void *, float *, float *, float *);


void classSHADOW_CTRL::move()
{
    LIGHT_LIST *pLt;
    unsigned char calc_plane;

    pLt = &Light.mShadow;
    if (pLt) {
        calc_plane = 0;
        {
            unsigned int i;
            LIGHT_HDR *pl;
            unsigned char type;
            for (i = 0; i < pLt->num; i++) {
                pl = pLt->pLight[i];
                if (pl->attr & 1) continue;
                type = Light.get_shadow_info(pl->shadow_no)->type;
                if (type == 1) {
                    calc_plane = 1;
                    break;
                }
            }
        }
        mTemp = (SHADOW_CTRL_TEMP *)0x70000000;
        {
            unsigned int i;
            SHADOW_CTRL_WORK *pWk;
            SHADOW_CTRL_TEMP *pTp;
            for (i = 0; i < mCtrl_pt; i++) {
                pWk = &mCtrl[i];
                pTp = &mTemp[i];
                switch (pWk->type) {
    case 0: {
        classACTOR *pp;
        sceVu0FVECTOR pos;
        float height;
        pp = (classACTOR *)pWk->pCore;
        pTp->pMod = &pp->mModel;
        pTp->pMod_ref = 0;
        pTp->group = 1;
        pTp->rad = pTp->pMod->mCenter_r;
        Vu0CopyVectorMoveW(pTp->pos, *pTp->pMod->mpCenter);
        Vu0CopyVectorMoveW(pTp->bpos, pTp->pMod->mPos);
        if (calc_plane) {
            if (pp->mFloor_check) {
                Vu0CopyVectorMoveW(pos, pTp->pos);
                pos[1] += 20.0f;
                if (floor_check_pos(DAT_004bd8c0, pos, &height, pTp->plane)) {
                    sceVu0Normalize(pTp->plane, pTp->plane);
                    pos[1] = height;
                    pTp->plane[3] = -(pTp->plane[0] * pos[0] + pTp->plane[1] * pos[1] + pTp->plane[2] * pos[2]);
                    Vu0CopyVectorMoveW(pTp->bpos, pos);
                }
            } else {
                Vu0CopyVectorMoveW(pTp->plane, pp->mPlane);
                pTp->plane[3] = -(pTp->plane[0] * pTp->bpos[0] + pTp->plane[1] * pTp->bpos[1] + pTp->plane[2] * pTp->bpos[2]);
            }
            Vu0CopyVectorMoveW(pp->mPlane, pTp->plane);
        }
        if (pp->mFlag & 0x20) {
            pTp->cancel = 1;
        } else {
            pTp->cancel = 0;
        }
        break;
    }
    case 1: {
        classACTOR *pp;
        sceVu0FVECTOR pos;
        float height;
        pp = (classACTOR *)pWk->pCore;
        pTp->pMod = &pp->mModel;
        pTp->pMod_ref = 0;
        pTp->group = 2;
        pTp->rad = pTp->pMod->mCenter_r;
        Vu0CopyVectorMoveW(pTp->pos, *pTp->pMod->mpCenter);
        Vu0CopyVectorMoveW(pTp->bpos, pTp->pMod->mPos);
        if (calc_plane) {
            if (pp->mFloor_check) {
                Vu0CopyVectorMoveW(pos, pTp->pos);
                if (floor_check_pos(DAT_004bd8c0, pos, &height, pTp->plane)) {
                    pos[1] = height;
                    pTp->plane[3] = -(pTp->plane[0] * pos[0] + pTp->plane[1] * pos[1] + pTp->plane[2] * pos[2]);
                    Vu0CopyVectorMoveW(pTp->bpos, pos);
                }
            } else {
                Vu0CopyVectorMoveW(pTp->plane, pp->mPlane);
                pTp->plane[3] = -(pTp->plane[0] * pTp->bpos[0] + pTp->plane[1] * pTp->bpos[1] + pTp->plane[2] * pTp->bpos[2]);
            }
            Vu0CopyVectorMoveW(pp->mPlane, pTp->plane);
        }
        if (pp->mFlag & 0x20) {
            pTp->cancel = 1;
        } else {
            pTp->cancel = 0;
        }
        break;
    }
    case 2: {
        classWEAPON *pp;
        pp = (classWEAPON *)pWk->pCore;
        pTp->pMod = &pp->mModel;
        pTp->group = 4;
        if (pp->mAttr & 0x400000) {
            pTp->pMod_ref = &pp->mpOwner->mModel;
        } else {
            pTp->pMod_ref = 0;
        }
        if (pp->mpOwner) {
            pTp->rad = pp->mpOwner->mModel.mCenter_r;
            if (pp->mpOwner->mModel.mpWmat) {
                Vu0CopyVectorMoveW(pTp->pos, *pp->mpOwner->mModel.mpCenter);
                Vu0CopyVectorMoveW(pTp->bpos, pp->mpOwner->mModel.mPos);
            }
            if (calc_plane) {
                Vu0CopyVectorMoveW(pTp->plane, pp->mpOwner->mPlane);
            }
            if (pp->mpOwner->mFlag & 0x20) {
                pTp->cancel = 1;
            } else {
                pTp->cancel = 0;
            }
        } else {
            pTp->rad = pTp->pMod->mCenter_r;
            if (pTp->pMod->mpWmat) {
                Vu0CopyVectorMoveW(pTp->pos, *pTp->pMod->mpCenter);
                Vu0CopyVectorMoveW(pTp->bpos, pTp->pMod->mPos);
                pTp->bpos[1] = pp->mPlane[3];
            }
            if (calc_plane) {
                Vu0CopyVectorMoveW(pTp->plane, pp->mPlane);
                pTp->plane[3] = -(pTp->plane[0] * pTp->bpos[0] + pTp->plane[1] * pTp->bpos[1] + pTp->plane[2] * pTp->bpos[2]);
            }
            pTp->cancel = 0;
        }
        break;
    }
    case 3: {
        classACTOR *pp;
        sceVu0FVECTOR pos;
        float height;
        pp = (classACTOR *)pWk->pCore;
        pTp->pMod = &pp->mModel;
        pTp->pMod_ref = 0;
        pTp->group = 8;
        pTp->rad = pTp->pMod->mCenter_r;
        Vu0CopyVectorMoveW(pTp->pos, *pTp->pMod->mpCenter);
        Vu0CopyVectorMoveW(pTp->bpos, pTp->pMod->mPos);
        if (calc_plane) {
            if (pp->mFloor_check) {
                Vu0CopyVectorMoveW(pos, pTp->pos);
                if (floor_check_pos(DAT_004bd8c0, pos, &height, pTp->plane)) {
                    pos[1] = height;
                    pTp->plane[3] = -(pTp->plane[0] * pos[0] + pTp->plane[1] * pos[1] + pTp->plane[2] * pos[2]);
                    Vu0CopyVectorMoveW(pTp->bpos, pos);
                }
            } else {
                Vu0CopyVectorMoveW(pTp->plane, pp->mPlane);
                pTp->plane[3] = -(pTp->plane[0] * pTp->bpos[0] + pTp->plane[1] * pTp->bpos[1] + pTp->plane[2] * pTp->bpos[2]);
            }
            Vu0CopyVectorMoveW(pp->mPlane, pTp->plane);
        }
        if (pp->mFlag & 0x20) {
            pTp->cancel = 1;
        } else {
            pTp->cancel = 0;
        }
        break;
    }
    case 4: {
        classACTOR *pp;
        sceVu0FVECTOR pos;
        float height;
        pp = (classACTOR *)pWk->pCore;
        pTp->pMod = &pp->mModel;
        pTp->pMod_ref = 0;
        pTp->group = 16;
        pTp->rad = pTp->pMod->mCenter_r;
        Vu0CopyVectorMoveW(pTp->pos, *pTp->pMod->mpCenter);
        Vu0CopyVectorMoveW(pTp->bpos, pTp->pMod->mPos);
        if (calc_plane) {
            Vu0CopyVectorMoveW(pos, pTp->pos);
            if (floor_check_pos(DAT_004bd8c0, pos, &height, pTp->plane)) {
                pos[1] = height;
                pTp->plane[3] = -(pTp->plane[0] * pos[0] + pTp->plane[1] * pos[1] + pTp->plane[2] * pos[2]);
                Vu0CopyVectorMoveW(pTp->bpos, pos);
            }
            Vu0CopyVectorMoveW(pp->mPlane, pTp->plane);
        }
        if (pp->mFlag & 0x20) {
            pTp->cancel = 1;
        } else {
            pTp->cancel = 0;
        }
        break;
    }
                }
            }
        }
        {
            unsigned int i;
            LIGHT_HDR *pl;
            for (i = 0; i < pLt->num; i++) {
                pl = pLt->pLight[i];
                if (pl->attr & 1) continue;
                switch (pl->id_lo) {
                case 1:
                    move_infinite((LIGHT_INFINITE *)pl);
                    break;
                case 2:
                    move_point((LIGHT_POINT *)pl);
                    break;
                case 3:
                    move_spot((LIGHT_SPOT *)pl);
                    break;
                }
            }
        }
    }
    mCtrl_pt = 0;
}

#endif
