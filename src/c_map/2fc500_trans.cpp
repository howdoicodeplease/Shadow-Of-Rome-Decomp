// Recovered from c_map.cpp: trans at 0x2fc500, 4096 bytes.
// Fable clean C

// classMAP::trans at 0x2fc500, 4096 bytes (c_map.cpp).

#ifndef RECOVERED_TRANS_CPP
#define RECOVERED_TRANS_CPP

#include "include/vu0.h"

class classANM_SPR;
class classMESSAGE;
class classWORK_MAN;
class classEMNPC_CORE;

class classMODEL {
public:
    unsigned char _pad_0[0x40];
    float mPos_x;                           // +0x40
    float mPos_y;                           // +0x44
    float mPos_z;                           // +0x48
    float mPos_w;
    unsigned char _pad_50[0x12];
    short mDir_y;                           // +0x62
};

class classCHARACTER {
public:
    unsigned char mBe_flag;                 // +0x000
    unsigned char mGroup;                   // +0x001
    unsigned char mId;                      // +0x002
    unsigned char _pad_3[0x20 - 3];
    unsigned long mCondition;               // +0x020
    unsigned char _pad_28[0x50 - 0x28];
    classMODEL mModel;                      // +0x050
    unsigned char _pad_b4[0x382 - 0xb4];
    short mLife;                            // +0x382
    unsigned char _pad_384[0x4d3 - 0x384];
    signed char mMap_color;                 // +0x4d3
};

class classPLAYER : public classCHARACTER {
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST * mpNext;
    classCHARACTER * mpWork;
};

struct MAP_SYMBOL_DATA {
    short mStage;                           // +0x0
    short mArea0;                           // +0x2
    short mArea1;                           // +0x4
    short mX;                               // +0x6
    short mY;                               // +0x8
    short mScale;                           // +0xa
};

struct MAP_LEGEND_DATA {
    signed char mSpr;
    signed char mColor;
    unsigned short mMess;
    short mSize;
    short _pad;
};

class classMAP {
public:
    classANM_SPR * mpAnm_spr0;              // +0x00
    classANM_SPR * mpAnm_spr1;              // +0x04
    unsigned char _pad_8[4];
    unsigned char mDisp_flag;               // +0x0c
    unsigned char mStatus;                  // +0x0d
    unsigned char _pad_e[2];
    short mBlink;                           // +0x10
    short mBase_x;                          // +0x12
    short mBase_y;                          // +0x14
    short mClip_x0;                         // +0x16
    short mClip_y0;                         // +0x18
    short mClip_x1;                         // +0x1a
    short mClip_y1;                         // +0x1c
    unsigned char _pad_1e[0x34 - 0x1e];
    int mOrg_x;                             // +0x34
    int mOrg_y;                             // +0x38
    unsigned char _pad_3c[0x44 - 0x3c];
    float mPos_x;                           // +0x44
    float mPos_z;                           // +0x48
    unsigned char _pad_4c[0x54 - 0x4c];
    float mScale_x;                         // +0x54
    float mScale_z;                         // +0x58
    void trans(void);
};

extern classWORK_MAN DAT_004e69e0;
extern WORK_MAN_LIST * DAT_004e69e4;
extern WORK_MAN_LIST * DAT_004e69e8;
extern WORK_MAN_LIST * DAT_004e69f0;
extern WORK_MAN_LIST * DAT_004e6a00;
extern unsigned int DAT_004ea16c;
extern unsigned char DAT_00551404;
extern unsigned char DAT_0055140f;
extern unsigned short DAT_004be2e8;
extern unsigned short DAT_00552b30;
extern MAP_LEGEND_DATA DAT_00469200[];
extern unsigned int DAT_004691d0[];
extern unsigned int DAT_004691d4;
extern unsigned int DAT_004691e8;
extern unsigned int DAT_004691ec;
extern MAP_SYMBOL_DATA DAT_00467700[];
extern unsigned int DAT_00469250[];
extern classMESSAGE DAT_004f0830;
extern unsigned int DAT_00551c00[];

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" int spr_gp_disp(classANM_SPR *, unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);
extern "C" short mess_print(classMESSAGE *, unsigned short, unsigned char, short, short, unsigned int, unsigned int, unsigned char);
extern "C" int get_print_size(classMESSAGE *, int *, unsigned short, unsigned char, unsigned int);
extern "C" int neck_dir_calc(classEMNPC_CORE *, int);

#define LANG ((unsigned char)(DAT_0055140f ? 3 : 0))
#define MAP_X(px) ((int)((float)mOrg_x + ((px) - mPos_x) / mScale_x))
#define MAP_Y(pz) ((int)((float)mOrg_y + ((pz) - mPos_z) / mScale_z))
#define ABS(x) ((x) < 0.0f ? -(x) : (x))


inline int flag_ck(int f)
{
    return f;
}
inline int flag_ck(unsigned int *tbl, unsigned int no)
{
    unsigned int *p = &tbl[no >> 5];
    return *p & (1 << (no & 31));
}
void classMAP::trans(void)
{
    int sx;
    int sy;
    short base_x;
    short base_y;
    classPLAYER * pPl;
    int pl_size;
    int em_size;
    MAP_SYMBOL_DATA * pMsd;
    classMODEL * pObj;
    MAP_LEGEND_DATA * pMld;
    MAP_SYMBOL_DATA * pMsd2;
    short spr_id;
    unsigned char exit_flag;
    sceVu0IVECTOR size;
    short x;
    WORK_MAN_LIST * pList;
    classCHARACTER * pChr;
    unsigned int height;
    unsigned int arrow_rgba;
    int color;
    short neck_dir;
    short py;
    int kind;
    unsigned int attr;
    int y;
    int ty;
    classMODEL * pObj2;
    int i;

    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    pl_size = 256;
    em_size = pl_size;
    if (!mDisp_flag) return;
    if (DAT_004ea16c & 0x40000000) return;
    if (mStatus & 2) return;

    pMld = DAT_00469200;
    base_y = mBase_y;
    base_x = mBase_x;
    attr = (DAT_00551404 != 1 ? 119 : 102) | 0x2c00;
    for (y = 0; pMld->mSpr >= 0; pMld++, y++) {
        ty = base_y + y * 19 - 4;
        spr_gp_disp(mpAnm_spr1, pMld->mSpr, 4, base_x - 8, ty, 0xfffff9, 2,
                    DAT_004691d0[pMld->mColor] | 0x80000000, pMld->mSize, pMld->mSize, 0);
        mess_print(&DAT_004f0830, pMld->mMess, LANG, base_x + 7, ty - 10, attr, 0xfffffc, 96);
    }
    spr_gp_disp(mpAnm_spr1, 3, 76, base_x + 64, base_y + 64, 0xfffff9, 2, 0x80808080, 192, 192, 0);
    mBlink += 4;
    mBlink = (unsigned char)mBlink;

    for (pMsd = DAT_00467700; pMsd->mStage >= 0; pMsd++) {
        if (pMsd->mStage == DAT_004be2e8) {
            if (pMsd->mArea0 < 0 || pMsd->mArea0 == DAT_00552b30) {
                if (pMsd->mArea1 == 6) {
                    pl_size = (pMsd->mScale << 8) / 100;
                } else if (pMsd->mArea1 == 7) {
                    em_size = (pMsd->mScale << 8) / 100;
                }
            }
        }
    }

    pObj = &get_pl_work_adr(&DAT_004e69e0, 0, 0)->mModel;
    attr = mBlink > 128 ? 255 - mBlink : mBlink;
    attr = (attr << 24) | DAT_004691d4;
    spr_gp_disp(mpAnm_spr1, 0, 4, MAP_X(pObj->mPos_x), MAP_Y(pObj->mPos_z), 0xfffff9, 2,
                attr, pl_size, pl_size,
                (pObj->mDir_y + 2048) & 0xfff);

    pMsd2 = DAT_00467700;
    exit_flag = 0;
    for (; pMsd2->mStage >= 0; pMsd2++) {
        if (pMsd2->mStage != DAT_004be2e8) continue;
        spr_id = pMsd2->mArea0;
        if (spr_id < 0) spr_id = pMsd2->mArea1;
        else if (!flag_ck(exit_flag) && spr_id <= DAT_00552b30 && !(pMsd2->mArea1 < DAT_00552b30)) spr_id = 2;
        else spr_id = -1;
        if (spr_id == 2) {
            if (!flag_ck(exit_flag)) {
                exit_flag = 1;
            } else {
                spr_id = -1;
            }
        }
        switch (spr_id) {
        case 0:
            break;
        case 1:
        case 2:
        case 3:
            spr_gp_disp(mpAnm_spr1, DAT_00469250[spr_id], 4, pMsd2->mX, pMsd2->mY, 0xfffff9, 2, 0xc0808080,
                        (pMsd2->mScale << 8) / 100, (pMsd2->mScale << 8) / 100, 0);
            break;
        case 4:
            x = pMsd2->mX;
            get_print_size(&DAT_004f0830, size, 685, LANG, (DAT_00551404 != 1 ? 153 : 136) | 0xc00);
            x -= (short)(size[2] - 42);
            mess_print(&DAT_004f0830, 679, LANG, x, pMsd2->mY, (DAT_00551404 != 1 ? 153 : 136) | 0xc00, 0xfffffc, 96);
            break;
        case 5:
            mess_print(&DAT_004f0830, 685, LANG, pMsd2->mX, pMsd2->mY, (DAT_00551404 != 1 ? 153 : 136) | 0xc00, 0xfffffc, 96);
            break;
        }
    }

    if (pPl) {
        for (pList = DAT_004e69e8; pList; pList = pList->mpNext) {
            pChr = pList->mpWork;
            if (!(pChr->mBe_flag & 2)) continue;
            if (pChr->mLife < 0) continue;
            if (!(color = pChr->mMap_color)) continue;
            pObj = &pChr->mModel;
            x = MAP_X(pChr->mModel.mPos_x);
            py = MAP_Y(pChr->mModel.mPos_z);
            if (x < mClip_x0 || x > mClip_x1 || py < mClip_y0 || py > mClip_y1) continue;
            height = (unsigned int)ABS(pPl->mModel.mPos_y - pObj->mPos_y) >> 3;
            if (height > 100) height = 100;
            arrow_rgba = DAT_004691d0[color] | ((128 - height) << 24);
            neck_dir = (neck_dir_calc((classEMNPC_CORE *)pChr, -1) + 2048) & 0xfff;
            spr_gp_disp(mpAnm_spr1, 0, 4, MAP_X(pObj->mPos_x), MAP_Y(pObj->mPos_z), 0xfffff9, 2, arrow_rgba,
                        em_size, em_size, neck_dir);
        }
        for (pList = DAT_004e69e4; pList; pList = pList->mpNext) {
            pChr = pList->mpWork;
            if (!(pChr->mBe_flag & 2)) continue;
            if (!(color = pChr->mMap_color)) continue;
            pObj2 = &pChr->mModel;
            x = MAP_X(pChr->mModel.mPos_x);
            py = MAP_Y(pChr->mModel.mPos_z);
            if (x < mClip_x0 || x > mClip_x1 || py < mClip_y0 || py > mClip_y1) continue;
            height = (unsigned int)ABS(pPl->mModel.mPos_y - pObj2->mPos_y) >> 2;
            if (height > 100) height = 100;
            arrow_rgba = DAT_004691d0[color] | ((128 - height) << 24);
            neck_dir = (neck_dir_calc((classEMNPC_CORE *)pChr, -1) + 2048) & 0xfff;
            spr_gp_disp(mpAnm_spr1, 0, 4, MAP_X(pObj2->mPos_x), MAP_Y(pObj2->mPos_z), 0xfffff9, 2, arrow_rgba,
                        em_size, em_size, neck_dir);
        }
        for (pList = DAT_004e69f0; pList; pList = pList->mpNext) {
            pChr = pList->mpWork;
            if (!(pChr->mBe_flag & 2)) continue;
            if (pChr->mLife <= 0) continue;
            if (!(pChr->mCondition & 1)) continue;
            if (pChr->mId == 35) continue;
            if (pChr->mId == 42) continue;
            if (pChr->mId == 251) continue;
            if (pChr->mId == 252) continue;
            pObj = &pChr->mModel;
            sx = MAP_X(pChr->mModel.mPos_x);
            sy = MAP_Y(pChr->mModel.mPos_z);
            x = sx;
            py = sy;
            if (x < mClip_x0 || x > mClip_x1 || py < mClip_y0 || py > mClip_y1) continue;
            height = (unsigned int)ABS(pPl->mModel.mPos_y - pObj->mPos_y) >> 3;
            if (height > 100) height = 100;
            spr_gp_disp(mpAnm_spr1, 5, 4, sx, sy, 0xfffff9, 2, ((128 - height) << 24) | DAT_004691ec,
                        em_size, em_size, 0);
        }
        for (pList = DAT_004e6a00; pList; pList = pList->mpNext) {
            pChr = pList->mpWork;
            if (!(pChr->mBe_flag & 2)) continue;
            pObj = &pChr->mModel;
            sx = MAP_X(pChr->mModel.mPos_x);
            sy = MAP_Y(pChr->mModel.mPos_z);
            x = sx;
            py = sy;
            if (x < mClip_x0 || x > mClip_x1 || py < mClip_y0 || py > mClip_y1) continue;
            height = (unsigned int)ABS(pPl->mModel.mPos_y - pObj->mPos_y) >> 3;
            if (height > 100) height = 100;
            kind = 0;
            switch (pChr->mId) {
            case 63:
            case 70:
            case 69:
            case 64:
            case 65:
                kind = 1;
                break;
            case 25:
                kind = 2;
                break;
            }
            switch (kind) {
            case 0:
                break;
            case 1:
                spr_gp_disp(mpAnm_spr1, 5, 4, sx, sy, 0xfffff9, 2, ((128 - height) << 24) | DAT_004691ec,
                            em_size, em_size, 0);
                break;
            case 2:
                spr_gp_disp(mpAnm_spr1, 1, 4, sx, sy, 0xfffff9, 2, ((128 - height) << 24) | DAT_004691e8,
                            em_size, em_size, 0);
                break;
            }
        }
    }

    {
    unsigned int eve_mapchg[8] = { 0x87, 0x88, 0x89, 0x8a, 0x8b, 0x8c, 0x8d, 0x8e };
    for (i = 0; i < 8; i++) {
        if (flag_ck(&DAT_00551c00[396], eve_mapchg[i])) {
            spr_gp_disp(mpAnm_spr0, i + 1, 64, 0, 0, 0xfffff9, 2, 0x80808080, 256, 256, 0);
        }
    }
    }
    spr_gp_disp(mpAnm_spr0, 0, 0, 0, 0, 0xfffff9, 2, 0x80808080, 256, 256, 0);
    spr_gp_disp(mpAnm_spr0, 0, 0, 8, 8, 0xfffff9, 2, 0x30101010, 256, 256, 0);
}

#endif
