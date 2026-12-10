// Recovered from c_anm_spr.cpp: get_spr_gp_size at 0x334a40, 448 bytes.
// classANM_SPR::get_spr_gp_size: bounding box of a sprite group

#ifndef RECOVERED_GET_SPR_GP_SIZE_CPP
#define RECOVERED_GET_SPR_GP_SIZE_CPP

class classTEX_HANDLE;

struct ANM_HEADER {
    unsigned short m0;
    unsigned short mTex_size;       // +0x2
    unsigned short mPattern_num;    // +0x4
};

struct ANM_SPRITE {
    unsigned char _pad_0[2];
    unsigned char mU;               // +0x2
    unsigned char mV;               // +0x3
    unsigned short mUv_hi;          // +0x4
    unsigned char _pad_6[2];
    short mW;                       // +0x8
    short mH;                       // +0xa
    unsigned char _pad_c[8];
};

class classANM_SPR {
public:
    ANM_HEADER *mpAnm_head;
    void *mpSequence;
    classTEX_HANDLE *mpAnm_tex_handle;
    void *(mpTsq_head[4]);
    unsigned int mPattern_num;
    unsigned int mSequence_num;
    unsigned int *(mpPattern_list[310]);

    int get_spr_gp_size(int *size, unsigned int id, unsigned int attr, int parts_no);
};

int classANM_SPR::get_spr_gp_size(int *size, unsigned int id, unsigned int attr, int parts_no)
{
    int ret;
    int spr_num;
    int i;
    int x;
    int y;
    int w;
    int h;
    int stt;
    int end;
    int cx;
    int cy;
    ANM_SPRITE *pAsp;

    ret = 0;
    if (mpAnm_head && id < mpAnm_head->mPattern_num && id < 310 && mpPattern_list[id]) {
        size[1] = 0xffff;
        size[0] = 0xffff;
        size[3] = -0xffff;
        size[2] = -0xffff;
        spr_num = *mpPattern_list[id];
        pAsp = (ANM_SPRITE *)(mpPattern_list[id] + 1);
        if (attr & 4) {
            cx = ((((mpAnm_head->mTex_size >> 2) & 0x1f) + 1) << 5) >> 1;
            cy = ((((mpAnm_head->mTex_size >> 7) & 0x1f) + 1) << 5) >> 1;
        } else {
            cy = 0;
            cx = 0;
        }
        if (parts_no < 0 || parts_no >= spr_num) {
            stt = 0;
            end = spr_num;
        } else {
            stt = parts_no;
            end = parts_no + 1;
        }
        pAsp += stt;
        for (i = stt; i < end; i++, pAsp++) {
            x = pAsp->mU + ((pAsp->mUv_hi & 3) << 8) - cx;
            y = pAsp->mV + (((pAsp->mUv_hi >> 2) & 3) << 8) - cy;
            if (x < size[0]) size[0] = x;
            if (y < size[1]) size[1] = y;
            w = pAsp->mW + x;
            h = pAsp->mH + y;
            if (size[2] < w) size[2] = w;
            if (size[3] < h) size[3] = h;
        }
        size[2] -= size[0];
        size[3] -= size[1];
        ret = 1;
    }
    if (!ret) {
        size[3] = 0;
        size[2] = 0;
        size[1] = 0;
        size[0] = 0;
    }
    return ret;
}

#endif
