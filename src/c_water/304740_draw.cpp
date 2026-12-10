// Recovered from c_water.cpp: draw at 0x304740, 3568 bytes.
// classWATER_SURFACE::draw; three VIF packets per water path, 8-way type switch

// classWATER_SURFACE::draw at 0x304740 (c_water.cpp), 3568 bytes.
// Builds the three VIF packets for every active water path: the GS
// parameter packet (per water type), the texture/VU setup packet and the
// call packet that links them with the surface mesh, then enters it in
// the display list.

#ifndef RECOVERED_DRAW_CPP
#define RECOVERED_DRAW_CPP

#include "include/vu0.h"

typedef unsigned int u_long128 __attribute__((mode(TI)));

struct sceVif1Packet {
    unsigned int *pCurrent;
    u_long128 *pBase;
    u_long128 *pDmaTag;
    unsigned int *pVifCode;
};

struct sceGifTag {
    unsigned long NLOOP:15;
    unsigned long EOP:1;
    unsigned long pad16:16;
    unsigned long id:14;
    unsigned long PRE:1;
    unsigned long PRIM:11;
    unsigned long FLG:2;
    unsigned long NREG:4;
    unsigned long REGS0:4;
    unsigned long REGS1:4;
    unsigned long REGS2:4;
    unsigned long REGS3:4;
    unsigned long REGS4:4;
    unsigned long REGS5:4;
    unsigned long REGS6:4;
    unsigned long REGS7:4;
    unsigned long REGS8:4;
    unsigned long REGS9:4;
    unsigned long REGS10:4;
    unsigned long REGS11:4;
    unsigned long REGS12:4;
    unsigned long REGS13:4;
    unsigned long REGS14:4;
    unsigned long REGS15:4;
} __attribute__((aligned(16)));

struct WATER_PARAM {
    unsigned char type;             // +0x00
    float distortion;               // +0x04
    float light_power;              // +0x08
    unsigned long alpha;            // +0x10
    unsigned int tex_id;                // +0x18
    unsigned char tex_no;           // +0x1c
    unsigned char clut_no;          // +0x1d
    unsigned char _pad_1e[0x12];
    sceGifTag gif_tag;              // +0x30
    unsigned char _pad_40[0x40];
};

struct WATER_DEFINE {
    unsigned char disp_lv;
    unsigned char pri;
    unsigned char active;
    signed char path_num;
    float min_pos_x;
    float min_pos_z;
    float max_pos_x;
    float max_pos_z;
    float height;
    float influence;
    float min_height;
    float max_height;
    float decline_rate;
    unsigned short x_div_num;
    unsigned short z_div_num;
    unsigned int reserved;
    WATER_PARAM param[4];
};

struct WATER_VERTEX;
class classTEX_HANDLE;
class classVRAM;
class classDISPLAY_LIST;

class classWATER_SURFACE {
public:
    WATER_DEFINE mDefine_tbl;
    unsigned int mBe_flg;           // +0x230
    unsigned int mWidth;
    unsigned int mHeight;
    unsigned int mSize_x;
    unsigned int mSize_y;
    float *mpSpeed_buf[2];          // +0x244
    float *mpHeight_buf[2];         // +0x24c
    float *mpDiff_x_buf[2];         // +0x254
    float *mpDiff_z_buf[2];         // +0x25c
    WATER_VERTEX *mpVertex;         // +0x264
    unsigned int *mpColor[4];       // +0x268
    unsigned int m278;
    void *mpTag_buf;                // +0x27c
    unsigned int m280;
    unsigned int m284;
    void *mpTag[2][4];              // +0x288
    void draw(void);
    float cell_x() { return (mDefine_tbl.max_pos_x - mDefine_tbl.min_pos_x) / (float)(mWidth - 1); }
    float cell_z() { return (mDefine_tbl.max_pos_z - mDefine_tbl.min_pos_z) / (float)(mHeight - 1); }
    bool is_alloc() { return mpHeight_buf[0] ? true : false; }
};

struct GS_ENV {
    unsigned char pad0[64];
    unsigned long xyoffset;         // +0x40
};

struct VU_PROG {
    unsigned short size;
    unsigned short pad;
    void *pAddr;
};

extern sceVif1Packet DAT_005558b0;
extern classVRAM DAT_004ecd50;
extern unsigned char DAT_004ea14a;
extern void *DAT_004ecd3c;
extern GS_ENV *DAT_004ec27c;
extern VU_PROG DAT_0040c4d0;
extern classDISPLAY_LIST DAT_004ec4f0;

extern "C" {
void FUN_001026b0(sceVif1Packet *, u_long128 *);         // sceVif1PkInit
void FUN_001026c0(sceVif1Packet *);                      // sceVif1PkReset
void *FUN_001026d0(sceVif1Packet *);                     // sceVif1PkTerminate
void FUN_00102728(sceVif1Packet *, unsigned int);        // sceVif1PkCnt
void FUN_001027f0(sceVif1Packet *, void *, unsigned int, unsigned int, unsigned int, unsigned int); // sceVif1PkRef
void FUN_00102888(sceVif1Packet *, void *, unsigned int); // sceVif1PkCall
void FUN_001028f8(sceVif1Packet *, unsigned int);        // sceVif1PkEnd
void FUN_00102950(sceVif1Packet *, unsigned int);        // sceVif1PkRet
void FUN_001029a8(sceVif1Packet *, int, int, int, int);  // sceVif1PkOpenUpkCode
void FUN_00102a38(sceVif1Packet *);                      // sceVif1PkCloseUpkCode
void FUN_00102a88(sceVif1Packet *, int);                 // sceVif1PkOpenDirectCode
void FUN_00102ae0(sceVif1Packet *);                      // sceVif1PkCloseDirectCode
void FUN_00102b10(sceVif1Packet *, u_long128);           // sceVif1PkOpenGifTag
void FUN_00102b28(sceVif1Packet *);                      // sceVif1PkCloseGifTag
void FUN_00102be8(sceVif1Packet *, int, int);            // sceVif1PkAlign
void FUN_00102c68(sceVif1Packet *, unsigned int);        // sceVif1PkAddCode
void FUN_00102c98(sceVif1Packet *, u_long128);           // sceVif1PkAddData128
void FUN_00102ce8(sceVif1Packet *, unsigned int, unsigned long); // sceVif1PkAddGsAD
void FUN_00102f88(sceVif1Packet *, void *, int);         // sceVif1PkAddData
void frame_to_stencil_tag(classWATER_SURFACE *, sceVif1Packet *);
void scr0_stencil_tag(classWATER_SURFACE *, sceVif1Packet *);
classTEX_HANDLE *get_tex_handle(classVRAM *, unsigned char, unsigned int);
unsigned long get_tex0(classTEX_HANDLE *, unsigned char, unsigned char);
void entry(classDISPLAY_LIST *, void *, void *, unsigned char);
}

void classWATER_SURFACE::draw(void)
{
    sceGifTag gif_tag;
    sceVif1Packet *p = &DAT_005558b0;
    WATER_PARAM *pParam;
    void *pTag_set_texture;
    void *pTag_param;
    float distortion_scaling;
    float light_power_scaling;
    classTEX_HANDLE *pTexture;
    unsigned int texture_enable_flag = 1;
    unsigned int prim_type = 4;
    int path;
    unsigned long tex0;
    float vertex_mat[4][4];
    float tex_scale[4];
    float tex_offset[4];
    void *pTag_start;
    void *pTag_end;
    unsigned int wb_id = DAT_004ea14a;

    if (!mDefine_tbl.active) {
        return;
    }
    if (!mpTag_buf) {
        return;
    }
    if (!is_alloc()) {
        return;
    }
    for (path = 0; path < mDefine_tbl.path_num; path++) {
        pParam = &mDefine_tbl.param[path];
        if (!pParam->type) {
            continue;
        }
        FUN_001026b0(p, (u_long128 *)(((unsigned int)DAT_004ecd3c + 15) & ~15));
        FUN_001026c0(p);
        pTag_param = p->pCurrent;
        FUN_00102728(p, 0);
        FUN_00102c68(p, 0x13000000);
        FUN_00102c68(p, 0);
        FUN_00102a88(p, 0);
        gif_tag.NLOOP = 0;
        gif_tag.EOP = 1;
        gif_tag.PRE = 0;
        gif_tag.FLG = 0;
        gif_tag.NREG = 1;
        gif_tag.REGS0 = 14;
        FUN_00102b10(p, *(u_long128 *)&gif_tag);
        switch (pParam->type) {
        default:
        case 0:
        case 1:
            FUN_00102b28(p);
            FUN_00102ae0(p);
            frame_to_stencil_tag(this, p);
            FUN_00102a88(p, 0);
            gif_tag.NLOOP = 0;
            gif_tag.EOP = 1;
            gif_tag.PRE = 0;
            gif_tag.FLG = 0;
            gif_tag.NREG = 1;
            gif_tag.REGS0 = 14;
            FUN_00102b10(p, *(u_long128 *)&gif_tag);
            FUN_00102ce8(p, 0x08, 0x7fc00aUL | (892UL << 32));
            FUN_00102ce8(p, 0x3b, 128UL | (128UL << 32));
            FUN_00102ce8(p, 0x06, 0x64120f00UL | (6UL << 32));
            distortion_scaling = 1024.0f;
            light_power_scaling = 4.0f;
            break;
        case 2:
            FUN_00102b28(p);
            FUN_00102ae0(p);
            frame_to_stencil_tag(this, p);
            FUN_00102a88(p, 0);
            gif_tag.NLOOP = 0;
            gif_tag.EOP = 1;
            gif_tag.PRE = 0;
            gif_tag.FLG = 0;
            gif_tag.NREG = 1;
            gif_tag.REGS0 = 14;
            FUN_00102b10(p, *(u_long128 *)&gif_tag);
            FUN_00102ce8(p, 0x08, 0x7fc00aUL | (892UL << 32));
            FUN_00102ce8(p, 0x3b, 128UL | (128UL << 32));
            FUN_00102ce8(p, 0x06, 0x64120f00UL | (30UL << 32));
            distortion_scaling = 1024.0f;
            light_power_scaling = 4.0f;
            break;
        case 3:
            pTexture = get_tex_handle(&DAT_004ecd50, pParam->tex_id >> 24, pParam->tex_id & 0xffffffUL);
            if (pTexture) {
                tex0 = get_tex0(pTexture, pParam->tex_no, pParam->clut_no);
                FUN_00102ce8(p, 0x06, tex0);
                FUN_00102ce8(p, 0x08, 5);
                FUN_00102ce8(p, 0x3b, 127);
            }
            distortion_scaling = 0.02f;
            light_power_scaling = 1.0f;
            break;
        case 4:
            FUN_00102b28(p);
            FUN_00102ae0(p);
            scr0_stencil_tag(this, p);
            FUN_00102a88(p, 0);
            gif_tag.NLOOP = 0;
            gif_tag.EOP = 1;
            gif_tag.PRE = 0;
            gif_tag.FLG = 0;
            gif_tag.NREG = 1;
            gif_tag.REGS0 = 14;
            FUN_00102b10(p, *(u_long128 *)&gif_tag);
            FUN_00102ce8(p, 0x08, 0x3fc00aUL | (444UL << 32));
            FUN_00102ce8(p, 0x3b, 128UL | (128UL << 32));
            FUN_00102ce8(p, 0x06, 0x20a10f00UL | (6UL << 32));
            distortion_scaling = 1024.0f;
            light_power_scaling = 0.01f;
            break;
        case 5:
            pTexture = get_tex_handle(&DAT_004ecd50, pParam->tex_id >> 24, pParam->tex_id & 0xffffffUL);
            if (pTexture) {
                tex0 = get_tex0(pTexture, pParam->tex_no, pParam->clut_no);
                FUN_00102ce8(p, 0x06, tex0);
                FUN_00102ce8(p, 0x08, 0);
            } else {
                texture_enable_flag = 0;
            }
            distortion_scaling = 0.02f;
            light_power_scaling = 1.0f;
            break;
        case 6:
            pTexture = get_tex_handle(&DAT_004ecd50, pParam->tex_id >> 24, pParam->tex_id & 0xffffffUL);
            if (pTexture) {
                tex0 = get_tex0(pTexture, pParam->tex_no, pParam->clut_no);
                FUN_00102ce8(p, 0x06, (tex0 & 0xffffffe7ffffffffUL) | (24UL << 32));
            }
            FUN_00102ce8(p, 0x08, 0);
            distortion_scaling = 0.02f;
            light_power_scaling = 1.0f;
            break;
        case 7:
            prim_type = 2;
            texture_enable_flag = 0;
            pParam->gif_tag.NLOOP = 0;
            pParam->gif_tag.EOP = 0;
            pParam->gif_tag.PRE = 0;
            pParam->gif_tag.FLG = 0;
            pParam->gif_tag.NREG = 2;
            pParam->gif_tag.REGS0 = 1;
            pParam->gif_tag.REGS1 = 4;
            break;
        }
        FUN_00102b28(p);
        FUN_00102ae0(p);
        FUN_001028f8(p, 0);
        FUN_00102be8(p, 2, 0);
        DAT_004ecd3c = FUN_001026d0(p);

        FUN_001026b0(p, (u_long128 *)(((unsigned int)DAT_004ecd3c + 15) & ~15));
        FUN_001026c0(p);
        pTag_set_texture = p->pCurrent;
        FUN_00102728(p, 0);
        FUN_00102c68(p, 0x13000000);
        FUN_00102c68(p, 0);
        FUN_00102c68(p, 0x03000000);
        FUN_00102c68(p, 0x020001e2);
        FUN_00102a88(p, 0);
        gif_tag.NLOOP = 0;
        gif_tag.EOP = 1;
        gif_tag.PRE = 0;
        gif_tag.FLG = 0;
        gif_tag.NREG = 1;
        gif_tag.REGS0 = 14;
        FUN_00102b10(p, *(u_long128 *)&gif_tag);
        FUN_00102ce8(p, 0x47, 0x51000);
        FUN_00102ce8(p, 0x00, (unsigned long)prim_type | 8 | ((unsigned long)texture_enable_flag << 4) | 0x40);
        FUN_00102ce8(p, 0x42, pParam->alpha);
        FUN_00102b28(p);
        FUN_00102ae0(p);
        FUN_001029a8(p, 964, 108, 4, 4);
        sceVu0UnitMatrix(vertex_mat);
        vertex_mat[0][0] = cell_x();
        vertex_mat[1][1] = 1.0f;
        vertex_mat[2][2] = cell_z();
        vertex_mat[3][0] = mDefine_tbl.min_pos_x;
        vertex_mat[3][1] = mDefine_tbl.height;
        vertex_mat[3][2] = mDefine_tbl.min_pos_z;
        FUN_00102f88(p, vertex_mat, 4);
        tex_scale[0] = 1.0f / 512.0f;
        tex_scale[1] = 1.0f / 512.0f;
        tex_scale[2] = mDefine_tbl.min_height;
        tex_scale[3] = pParam->distortion * distortion_scaling;
        tex_offset[0] = 1791.5f * -tex_scale[0];
        tex_offset[1] = 1935.5f * -tex_scale[1];
        tex_offset[2] = mDefine_tbl.max_height;
        tex_offset[3] = pParam->light_power * light_power_scaling;
        FUN_00102c98(p, *(u_long128 *)tex_scale);
        FUN_00102c98(p, *(u_long128 *)tex_offset);
        FUN_00102a38(p);
        FUN_001027f0(p, pParam, 8, 0x01000404, 0x6c0883ca, 0);
        FUN_001027f0(p, DAT_0040c4d0.pAddr, DAT_0040c4d0.size, 0, 0, 0);
        FUN_001028f8(p, 0);
        FUN_00102be8(p, 2, 0);
        DAT_004ecd3c = FUN_001026d0(p);

        FUN_001026b0(p, (u_long128 *)(((unsigned int)DAT_004ecd3c + 15) & ~15));
        FUN_001026c0(p);
        pTag_start = p->pCurrent;
        FUN_00102728(p, 0);
        FUN_00102888(p, pTag_param, 0);
        FUN_00102888(p, pTag_set_texture, 0);
        FUN_00102888(p, mpTag[wb_id][path], 0);
        FUN_00102728(p, 0);
        FUN_00102a88(p, 0);
        gif_tag.NLOOP = 0;
        gif_tag.EOP = 1;
        gif_tag.PRE = 0;
        gif_tag.FLG = 0;
        gif_tag.NREG = 1;
        gif_tag.REGS0 = 14;
        FUN_00102b10(p, *(u_long128 *)&gif_tag);
        FUN_00102ce8(p, 0x18, DAT_004ec27c->xyoffset);
        FUN_00102b28(p);
        FUN_00102ae0(p);
        FUN_00102be8(p, 2, 0);
        pTag_end = p->pCurrent;
        FUN_00102950(p, 0);
        FUN_00102be8(p, 2, 0);
        DAT_004ecd3c = FUN_001026d0(p);
        entry(&DAT_004ec4f0, pTag_start, pTag_end, mDefine_tbl.disp_lv);
    }
}

#endif
