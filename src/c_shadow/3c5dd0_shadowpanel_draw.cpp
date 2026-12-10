// Recovered from c_shadow.cpp: shadowpanel_draw at 0x3c5dd0, 3360 bytes.
// VU0 helpers in vu0.h; the joint loop asm starts with .set reorder, which ends the scheduling block so lui stays after the count reload

// classSHADOW::shadowpanel_draw at 0x3c5dd0, 3360 bytes (c_shadow.cpp).
// Draws the joint-panel shadows: for every panel-type shadow work, the
// model's joint positions are pulled into the scratchpad, flattened onto the
// shadow plane, and each joint/parent pair becomes a textured quad whose
// alpha fades with the height above the plane.

#ifndef RECOVERED_SHADOWPANEL_DRAW_CPP
#define RECOVERED_SHADOWPANEL_DRAW_CPP

#include "include/vu0.h"

typedef unsigned long u_long;
typedef unsigned int u_long128 __attribute__((mode(TI)));

union QWORD {
    unsigned long I64[2];
    unsigned int I32[4];
    unsigned short I16[8];
    unsigned char I8[16];
    u_long128 I128;
} __attribute__((aligned(16)));

class classTEX_HANDLE;
class classVRAM;

struct MOD_SHADOWPANEL_TBL {
    float Attenuation;
    float Expansion;
    unsigned char Thick[64];
    unsigned char Alpha[64];
};

struct MOD_OBJINFO_TBL {
    unsigned int Magic;
    unsigned short Version;
    unsigned short Kind_num;
    float Clip_dist;
    float Near_dist;
    float Midd_dist;
    float Scale;
    unsigned int Center_jnt_no;
    float Center_r;
    MOD_SHADOWPANEL_TBL *pShadow_panel_tbl;
    unsigned int reserved[3];
};

struct MOD_HEAD {
    unsigned char _pad_0[8];
    MOD_OBJINFO_TBL *pObj_info;     // +0x8
};

struct _JNT_WK {
    unsigned char _pad_0[213];
    unsigned char nOya;             // +0xd5
    unsigned short Attr;
    unsigned char _pad_d8[8];
};

class classMODEL {
public:
    unsigned char _pad_0[106];
    unsigned short mJnt_num;        // +0x6a
    unsigned char *mpJnt_parent;    // +0x6c
    unsigned char *mpJnt_info;      // +0x70
    float (*mpJnt_offset)[4];       // +0x74
    MOD_HEAD *mpMod;                // +0x78
    void *mpParts;                  // +0x7c
    _JNT_WK *mpJnt;                 // +0x80
    float mCenter_r;
    float (*mpCenter)[4];
    classTEX_HANDLE *mpTex_handle;
    float (*mpWmat)[4][4];          // +0x90
};

struct SHADOW_MODEL_PANEL {
    unsigned int type;
    classMODEL *pModel;
    classMODEL *pParent_model;
    unsigned int reserved;
    float light_dir[4];             // +0x10
    float plane[4];                 // +0x20
    float thickness;                // +0x30
    unsigned char alpha;            // +0x34
    unsigned char _pad_35[11];
};

struct SHADOW_PANEL_DEFINE {
    unsigned int tex_kind;
    unsigned char pix_no;
    unsigned char clut_no;
    unsigned char _pad_6[2];
};

class classSHADOW {
public:
    SHADOW_MODEL_PANEL mModel_work[128];
    unsigned int mModel_num;                // +0x2000
    SHADOW_PANEL_DEFINE mShadow_panel_def;  // +0x2004
    void shadowpanel_draw(void);
};

struct sceDmaChan;

struct GS { unsigned int pad[3]; u_long *p; };
extern GS GSYS;
extern QWORD *DAT_004b1f5c __attribute__((section(".sdata")));
extern QWORD *DAT_004b1f60 __attribute__((section(".sdata")));
extern QWORD *DAT_004b1f64 __attribute__((section(".sdata")));
extern QWORD *DAT_004ecd3c;
extern classVRAM DAT_004ecd50;
extern float DAT_004d38b0[4][4];
extern char DAT_004d3b70[];
extern float DAT_00484cf0[4][4];    // texstq_data

extern "C" {
sceDmaChan *sceDmaGetChan(int);
int sceDmaSendN(sceDmaChan *, void *, int);
int sceDmaSendI(sceDmaChan *, void *, int);
int sceDmaSync(sceDmaChan *, int, int);
int FlushCache(int);
classTEX_HANDLE *get_tex_handle(classVRAM *, unsigned char, unsigned int);
unsigned long get_tex0(classTEX_HANDLE *, unsigned int, unsigned int);
void Vu0_make_matrix_shadow(float (*)[4], float *, float *);
int Vu0_rot_trans_pers_NClip_Zofs(int *, float *, float (*)[4], float *, int);
void entry(void *, void *, void *, unsigned int);
}

#define D8_SADR (*(volatile unsigned int *)0x1000d080)
#define D9_SADR (*(volatile unsigned int *)0x1000d480)
#define D_SQWC (*(volatile unsigned int *)0x1000e030)
#define SPR(a) ((void *)(0x70000000 + (a)))

inline void gif_close(QWORD *p, int eop)
{
    unsigned short nloop;
    unsigned int flg;
    unsigned int nreg;

    flg = DAT_004b1f64->I32[1] >> 26 & 3;
    nreg = DAT_004b1f64->I32[1] >> 28 & 0xf;
    switch (flg) {
    case 0:
    case 2:
        nloop = (p - DAT_004b1f64) - 1;
        break;
    case 1:
        nloop = ((p - DAT_004b1f64) - 1) * 2 / nreg;
        break;
    }
    DAT_004b1f64->I16[0] = nloop | (eop << 15);
}

inline void vif_close(QWORD *p)
{
    DAT_004b1f60->I32[3] = ((p - DAT_004b1f60) - 1) | 0x50000000;
}

inline void dma_close(QWORD *p)
{
    DAT_004b1f5c->I16[0] = (p - DAT_004b1f5c) - 1;
}

inline void dma_open(QWORD *&p, unsigned int id)
{
    p->I32[0] = id;
    p->I32[1] = 0;
    p->I32[2] = 0;
    p->I32[3] = 0;
    DAT_004b1f5c = p;
    p++;
}

inline void vif_open_in(QWORD *&p)
{
    p--;
    DAT_004b1f60 = p;
    p++;
}

inline void gif_open(QWORD *&p, u_long tag, u_long regs)
{
    p->I64[0] = tag;
    p->I64[1] = regs;
    DAT_004b1f64 = p;
    p++;
}

#define AD(d, r) (pTag_end->I64[0] = (d), pTag_end->I64[1] = (r), pTag_end++)

void classSHADOW::shadowpanel_draw(void)
{
    QWORD *pTag_begin;
    QWORD *pTag_end;
    sceVu0FVECTOR *texstq;
    unsigned long tex0;
    float zofs;
    SHADOW_PANEL_DEFINE *pDefine;
    QWORD *pb;
    QWORD *p;
    classTEX_HANDLE *pTexture;
    unsigned int model;

    zofs = -48.0f;
    texstq = (float (*)[4])SPR(0xfc0);
    pDefine = &mShadow_panel_def;
    D9_SADR = 0xfc0;
    sceDmaSendN(sceDmaGetChan(9), DAT_00484cf0, 4);
    FlushCache(0);
    pb = DAT_004ecd3c;
    pTag_end = (QWORD *)((((unsigned int)pb + 15) & ~15) | 0x20000000);
    if (pTag_end == 0) {
        return;
    }
    pTag_begin = pTag_end;
    pTexture = get_tex_handle(&DAT_004ecd50, 0, pDefine->tex_kind);
    if (pTexture) {
        tex0 = get_tex0(pTexture, pDefine->pix_no, pDefine->clut_no);
    } else {
        return;
    }
    dma_open(pTag_end, 0x10000000);
    vif_open_in(pTag_end);
    gif_open(pTag_end, 0x1000000000000000UL, 0xe);
    AD(68, 66);
    AD(0, 8);
    AD(97, 20);
    AD(0x51001, 71);
    AD(0xff00000000080000UL, 76);
    AD(92, 0);
    AD(tex0, 6);
    gif_close(pTag_end, 1);
    gif_open(pTag_end, 0xc400000000000000UL, 0);
    pTag_end[-1].I64[1] = 0x521521d21d21UL;

    for (model = 0; model < mModel_num; model++) {
        SHADOW_MODEL_PANEL *pWork = &mModel_work[model];
        classMODEL *pModel;
        MOD_OBJINFO_TBL *pObj_info;
        MOD_SHADOWPANEL_TBL *pShadow_panel;
        _JNT_WK *pJnt;
        unsigned int jnt_num;
        float atn;
        float rhatn;
        float expansion;
        float *shadow_normal;
        float (*smat)[4];
        float *light_dir;
        float *shadow_height;
        unsigned int jnt_ofs;
        unsigned int jnt;

        if (pWork->type != 1) continue;
        pModel = pWork->pModel;
        pObj_info = pModel->mpMod->pObj_info;
        if (pObj_info == 0) continue;
        pShadow_panel = pObj_info->pShadow_panel_tbl;
        if (pShadow_panel == 0) continue;
        pJnt = pModel->mpJnt;
        jnt_num = pModel->mJnt_num;
        D9_SADR = 0;
        D_SQWC = 0x10003;
        sceDmaSendI(sceDmaGetChan(9), pModel->mpWmat[0][3], jnt_num);
        atn = pShadow_panel->Attenuation;
        rhatn = 1.0f / atn;
        expansion = pShadow_panel->Expansion;
        shadow_normal = (float *)SPR(0xc10);
        sceVu0CopyVector(shadow_normal, pWork->plane);
        smat = (float (*)[4])SPR(0xc40);
        light_dir = (float *)SPR(0xc20);
        sceVu0ScaleVector(light_dir, pWork->light_dir, -1.0f);
        Vu0_make_matrix_shadow(smat, pWork->plane, light_dir);
        p = 0;
        shadow_height = (float *)SPR(0xe00);
        Vu0LoadMatrixVf1(smat);
        sceDmaSync(sceDmaGetChan(9), 0, 0);
        { float (*v)[4]; int n; float *dy; n = jnt_num; v = (float (*)[4])SPR(0); dy = shadow_height; Vu0ApplyVf1YDiffLoop(v, n, dy); }

        for (jnt = 1; jnt < jnt_num; jnt++) {
            float *shadow_scale;
            float *to_vec;
            unsigned int base;
            unsigned int nOya;
            float thick;
            unsigned char jnt_info;
            float dist_alpha1;
            float dist_alpha2;
            float *side_vec;
            float (*world_pos)[4];
            unsigned int draw_flg;
            int *ivec1;
            int *ivec2;
            int *ivec3;
            int *ivec4;
            float *q;
            unsigned int color1;
            unsigned int color2;
            float (*fvec)[4];
            QWORD *pPacket;

            nOya = pJnt[jnt].nOya;
            thick = pShadow_panel->Thick[jnt];
            if (thick == 0.0f) continue;
            if (!pShadow_panel->Alpha[jnt] && pShadow_panel->Alpha[nOya]) continue;
            jnt_info = pModel->mpJnt_info[jnt];
            if (jnt_info == 2 || jnt_info == 8) continue;
            if (pJnt[jnt].nOya == 0xff) continue;
            dist_alpha1 = rhatn * (atn - shadow_height[jnt]);
            dist_alpha2 = rhatn * (atn - shadow_height[nOya]);
            if (!(0.0f <= dist_alpha1)) {
                dist_alpha1 = 0.0f;
            } else {
                dist_alpha1 = dist_alpha1;
            }
            if (1.0f < dist_alpha1) {
                dist_alpha1 = 1.0f;
            } else {
                dist_alpha1 = dist_alpha1;
            }
            if (!(0.0f <= dist_alpha2)) {
                dist_alpha2 = 0.0f;
            } else {
                dist_alpha2 = dist_alpha2;
            }
            if (1.0f < dist_alpha2) {
                dist_alpha2 = 1.0f;
            } else {
                dist_alpha2 = dist_alpha2;
            }
            if (dist_alpha1 == 0.0f && dist_alpha2 == 0.0f) continue;
            base = 0x70000000;
            world_pos = (float (*)[4])(base | 0xca0);
            shadow_scale = (float *)(base | 0xce0);
            shadow_scale[0] = thick + expansion * (1.0f - dist_alpha1);
            { unsigned int o = nOya * 16; unsigned int jo = base;
            to_vec = (float *)(jo + o);
            o = jnt * 16; jo += o;
            Vu0ShadowPanelQuad(world_pos, to_vec, (float *)jo, shadow_normal, shadow_scale);
            }
            ivec1 = (int *)(base | 0xd00);
            ivec2 = (int *)(base | 0xd10);
            ivec3 = (int *)(base | 0xd20);
            ivec4 = (int *)(base | 0xd30);
            q = (float *)(base | 0xd40);
            draw_flg = 0xffffffff;
            draw_flg &= Vu0_rot_trans_pers_NClip_Zofs(ivec1, world_pos[0], DAT_004d38b0, &q[0], (int)zofs);
            draw_flg &= Vu0_rot_trans_pers_NClip_Zofs(ivec2, world_pos[1], DAT_004d38b0, &q[1], (int)zofs);
            draw_flg &= Vu0_rot_trans_pers_NClip_Zofs(ivec3, world_pos[2], DAT_004d38b0, &q[2], (int)zofs);
            draw_flg &= Vu0_rot_trans_pers_NClip_Zofs(ivec4, world_pos[3], DAT_004d38b0, &q[3], (int)zofs);
            if (!draw_flg) continue;
            dist_alpha1 *= (1.0f / 128.0f) * (float)pShadow_panel->Alpha[jnt];
            dist_alpha2 *= (1.0f / 128.0f) * (float)pShadow_panel->Alpha[nOya];
            color1 = (unsigned char)(unsigned int)(pWork->alpha * dist_alpha1) << 24;
            {
            unsigned int t = (unsigned int)(pWork->alpha * dist_alpha2);
            fvec = (float (*)[4])SPR(0xf80);
            t &= 0xff; color2 = t << 24;
            }
            Vu0ScaleMatrixRows(fvec, texstq, q, p);
            sceDmaSync(sceDmaGetChan(8), 0, 0);
            pPacket = (QWORD *)SPR(0xf00);
            pPacket->I32[0] = color1;
            ((float *)pPacket)[1] = fvec[0][2];
            ((float *)pPacket)[2] = fvec[0][0];
            ((float *)pPacket)[3] = fvec[0][1];
            ((short *)pPacket)[8] = ivec1[0];
            ((short *)pPacket)[9] = ivec1[1];
            ((int *)pPacket)[5] = ivec1[2];
            ((int *)pPacket)[6] = color1;
            ((float *)pPacket)[7] = fvec[1][2];
            ((float *)pPacket)[8] = fvec[1][0];
            ((float *)pPacket)[9] = fvec[1][1];
            ((short *)pPacket)[20] = ivec2[0];
            ((short *)pPacket)[21] = ivec2[1];
            ((int *)pPacket)[11] = ivec2[2];
            ((int *)pPacket)[12] = color2;
            ((float *)pPacket)[13] = fvec[2][2];
            ((float *)pPacket)[14] = fvec[2][0];
            ((float *)pPacket)[15] = fvec[2][1];
            ((short *)pPacket)[32] = ivec3[0];
            ((short *)pPacket)[33] = ivec3[1];
            ((int *)pPacket)[17] = ivec3[2];
            ((int *)pPacket)[18] = color2;
            ((float *)pPacket)[19] = fvec[3][2];
            ((float *)pPacket)[20] = fvec[3][0];
            ((float *)pPacket)[21] = fvec[3][1];
            ((short *)pPacket)[44] = ivec4[0];
            ((short *)pPacket)[45] = ivec4[1];
            ((int *)pPacket)[23] = ivec4[2];
            D8_SADR = 0xf00;
            sceDmaSendN(sceDmaGetChan(8), (void *)((unsigned int)pTag_end & 0x0fffffff), 6);
            pTag_end += 6;
        }
    }
    gif_close(pTag_end, 1);
    gif_open(pTag_end, 0x1000000000000000UL, 0xe);
    AD(0x517fd, 71);
    AD(GSYS.p[4], 76);
    gif_close(pTag_end, 1);
    vif_close(pTag_end);
    dma_close(pTag_end);
    {
        QWORD *pEnd = pTag_end;
        dma_open(pTag_end, 0x70000000);
        DAT_004ecd3c = (QWORD *)((unsigned int)pTag_end & 0x0fffffff);
        entry(DAT_004d3b70, (void *)((unsigned int)pTag_begin & 0x0fffffff), (void *)((unsigned int)pEnd & 0x0fffffff), 5);
    }
    sceDmaSync(sceDmaGetChan(8), 0, 0);
}

#endif
