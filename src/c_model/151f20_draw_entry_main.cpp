// Recovered from c_model.cpp: draw_entry_main at 0x151f20, 1988 bytes.
// classMODEL::draw_entry_main byte-exact

// Recovered from c_model.cpp: classMODEL::draw_entry_main at 0x151f20, 1988 bytes.
// View-clip test of the model's bounding sphere, light matrix setup (the
// fixed "flash" light when bit 0x80 is set, otherwise classLIGHT::apply),
// part visibility flags, pulsing base colour, then DMA tag entry (normal,
// or stencil-before/after when bit 0x80000000 is set).
// The Lc rows go through small inline setters: retail keeps every constant
// in its own FPR and reloads mpLc per store, which plain assignments do not
// reproduce. `i` doubles as the light angle and as the frame counter.

#ifndef RECOVERED_DRAW_ENTRY_MAIN_CPP
#define RECOVERED_DRAW_ENTRY_MAIN_CPP

#include "include/vu0.h"

class classLIGHT;
class classMD_SYS;
class classSYSTEM;

struct QWORD { unsigned long I64[2]; } __attribute__((aligned(16)));
struct MAT44 { float m[4][4]; } __attribute__((aligned(16)));

class SPHERE {
public:
    float X;
    float Y;
    float Z;
    float R;
} __attribute__((aligned(16)));

struct MD_PARTS_WORK {
    unsigned char _pad_0[4];
    unsigned int Attribute;         // +0x4
    unsigned char _pad_8[0xe0 - 8];
    int mE0;               // +0xe0
    unsigned char _pad_e4[0x180 - 0xe4];
};

struct MOD_HEAD {
    unsigned char _pad_0[6];
    unsigned char m6;
};

struct MD_OBJ_TO_STENCIL_TRANS { unsigned char _pad[880]; };
struct MD_STENCIL_TO_FRAME_TRANS { unsigned char _pad[864]; unsigned int Tag[4]; };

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
    unsigned char _pad_8c[0xe0 - 0x8c];
    QWORD mParts_disp_on;           // +0xe0
    QWORD mParts_disp_off;          // +0xf0
    unsigned char _pad_100[0x20];
    classMODEL_BASE *mpOya_model;   // +0x120
    float (*mpScale)[4];            // +0x124
    unsigned int mParts_disp_attr;  // +0x128
    unsigned int mParts_disp_old;   // +0x12c
    unsigned char _pad_130[0x18];
    QWORD *mpTag_start;             // +0x148
    QWORD *mpTag_end;               // +0x14c
    QWORD *mpTag_end_ex;            // +0x150
    void *mpFt;                     // +0x154
    void *mpFenv;                   // +0x158
    float ((*mpLc)[4])[4];          // +0x15c
    float ((*mpLv)[4])[4];          // +0x160
    void SetLcE(int i, int j, float x) { (*mpLc)[i][j] = x; }
    void SetLc(int i, float x, float y, float z, float w)
    {
        (*mpLc)[i][0] = x; (*mpLc)[i][1] = y; (*mpLc)[i][2] = z; (*mpLc)[i][3] = w;
    }
};

class classMODEL : public classMODEL_BASE {
public:
    void draw_entry_main(QWORD * pTag_addr);
};

extern float DAT_004d3ab0[4][4];
extern classLIGHT DAT_00503b80;
extern MAT44 DAT_004d3a30;
extern float DAT_004232f0[];
extern classMD_SYS DAT_004d3b70;
extern classSYSTEM DAT_004ea140;
extern float DAT_004d38b0[4][4];
extern unsigned int DAT_004ecd34;

extern "C" void set_parts_all_vu_type(classMODEL_BASE *, unsigned int);
extern "C" unsigned int apply(classLIGHT *, classMODEL *, int);
extern "C" void parts_disp_change_set(classMODEL *);
extern "C" void parts_disp_set(classMODEL *);
extern "C" void parts_tag_link(classMODEL *);
extern "C" void set_base_color(classMODEL_BASE *, unsigned int, unsigned int, unsigned int);
extern "C" void entry(classMD_SYS *, QWORD *, QWORD *, unsigned int);
extern "C" void entry_i(classMD_SYS *, QWORD *, QWORD *, QWORD *, unsigned int);
extern "C" int Vu0_rot_trans_pers_NClip_Zofs(int *, float *, float (*)[4], unsigned int, int);
extern "C" void * packet_malloc(classSYSTEM *, unsigned int);
extern "C" void draw_entry_stencil_before(classMODEL *, MD_OBJ_TO_STENCIL_TRANS *);
extern "C" void draw_entry_stencil_after(classMODEL *, MD_STENCIL_TO_FRAME_TRANS *);
extern "C" void ot_semi_entry(classMD_SYS *, MD_OBJ_TO_STENCIL_TRANS *, unsigned int *, unsigned int, unsigned int);

static inline unsigned int BitChk(QWORD *q, int no) { unsigned int *p = (unsigned int *)q + (no >> 5); return *p & (1 << (no & 0x1f)); }

static inline float SinF(short a) { return DAT_004232f0[a & 0xfff]; }
static inline float CosF(short a) { return DAT_004232f0[(a + 0x400) & 0xfff]; }
#define SIN(a) SinF(a)
#define COS(a) CosF(a)

void classMODEL::draw_entry_main(QWORD * pTag_addr)
{
    float (*pPos)[4];
    float center_r;
    unsigned int col;
    int i;
    SPHERE sphere;
    sceVu0IVECTOR cv;
    bool flg;
    MD_OBJ_TO_STENCIL_TRANS * pStncl;
    MD_STENCIL_TO_FRAME_TRANS * pFrame;

    if (mAttribute & 0x200) mAttribute |= 0x400000;
    else mAttribute &= ~0x400000;
    if (mAttribute & 0x80) mAttribute |= 0x800000;
    else mAttribute &= ~0x800000;
    if (mAttribute & 1) return;

    if (mpOya_model == 0) {
        pPos = mpCenter;
        center_r = mCenter_r;
    } else {
        if (mpOya_model->mAttribute & 1) return;
        pPos = mpOya_model->mpCenter;
        center_r = mpOya_model->mCenter_r;
    }
    set_parts_all_vu_type(this, 0);

    if (!(mAttribute & 0x20)) {
        *(__int128 *)&sphere = *(__int128 *)pPos;
        sphere.R = center_r;
        if (Vu0ViewClipFlag(DAT_004d3ab0, &sphere.X) & 0xf0) {
            mAttribute |= 0x1000000;
            return;
        }
        mAttribute &= ~0x1000000;
    } else {
        mAttribute &= ~0x1000000;
    }

    if (mpOya_model && (mpOya_model->mAttribute & 0x800000)) {
        mAttribute |= 0x800080;
    }

    if (!(mAttribute & 0x80)) {
        apply(&DAT_00503b80, this, 31);
    } else {
        sceVu0CopyMatrix(*mpLv, DAT_004d3a30.m);
        i = DAT_004ecd34 << 4;
        (*mpLv)[0][2] = SIN(i);
        (*mpLv)[2][2] = COS(i);
        SetLc(0, 0.0f, 0.0f, 0.0f, 0.0f);
        SetLc(1, 0.0f, 0.0f, 0.0f, 0.0f);
        SetLcE(2, 0, 0.75f + SIN(i) / 4.0f);
        SetLcE(2, 1, 1.0f);
        SetLcE(2, 2, 0.75f + COS((unsigned int)i >> 1) / 4.0f);
        SetLcE(2, 3, 0.0f);
        SetLc(3, 1.0f, 1.0f, 1.0f, 0.0f);
    }

    if (mParts_disp_old != mParts_disp_attr) parts_disp_change_set(this);
    if (mpMod->m6 == 1) parts_disp_set(this);
    mParts_disp_old = mParts_disp_attr;

    if (mAttribute & 0x200) return;
    if (mpOya_model && (mpOya_model->mAttribute & 0x400000)) {
        mAttribute |= 0x400000;
        return;
    }

    for (i = 0; i < mParts_num; i++) {
        if (BitChk(&mParts_disp_off, i)) {
            mpParts[i].Attribute |= 0x8000000;
            mpParts[i].Attribute &= 0xfcffffff;
        }
        if (BitChk(&mParts_disp_on, i)) {
            mpParts[i].Attribute &= 0xf7ffffff;
        }
    }
    parts_tag_link(this);

    if (mAttribute & 0x80000) {
        col = 160.0f + 96.0f * DAT_004232f0[((mpParts->mE0 * 13 + (i = DAT_004ecd34)) & 0x3f) << 6];
        set_base_color(this, col, col, col);
    } else if (mAttribute_old & 0x80000) {
        set_base_color(this, 128, 128, 128);
    }

    if (!(mAttribute & 0x80000000)) {
        if (pTag_addr == 0) entry(&DAT_004d3b70, mpTag_start, mpTag_end, 6);
        else entry_i(&DAT_004d3b70, pTag_addr, mpTag_start, mpTag_end, 6);
    } else if (Vu0_rot_trans_pers_NClip_Zofs(cv, *pPos, DAT_004d38b0, 0x70001cec, 0) && cv[2] >= 0) {
        if (pTag_addr == 0) {
            flg = false;
            if (mpOya_model && mpOya_model->mpTag_end_ex) flg = true;
            if (!flg) {
                pStncl = (MD_OBJ_TO_STENCIL_TRANS *)packet_malloc(&DAT_004ea140, 880);
                pFrame = (MD_STENCIL_TO_FRAME_TRANS *)packet_malloc(&DAT_004ea140, 880);
                draw_entry_stencil_before(this, pStncl);
                mpTag_end->I64[0] = ((unsigned long)((unsigned int)pFrame & 0xfffffff) << 32) | 0x20000000;
                draw_entry_stencil_after(this, pFrame);
                ot_semi_entry(&DAT_004d3b70, pStncl, pFrame->Tag, cv[2], 3);
            } else {
                entry_i(&DAT_004d3b70, mpOya_model->mpTag_end_ex, mpTag_start, mpTag_end, 14);
            }
        } else {
            entry_i(&DAT_004d3b70, pTag_addr, mpTag_start, mpTag_end, 14);
            mpOya_model->mpTag_end_ex = mpTag_end;
        }
    }
    mAttribute_old = mAttribute;
}

#endif
