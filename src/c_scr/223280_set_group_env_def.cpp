// Recovered from c_scr.cpp: set_group_env_def at 0x223280, 340 bytes.
// small thread: classMODEL_SCR::set_group_env_def

#ifndef RECOVERED_SET_GROUP_ENV_DEF_CPP
#define RECOVERED_SET_GROUP_ENV_DEF_CPP

// classMODEL_SCR::set_group_env_def  0x223280  (340 bytes)  from c_scr.cpp
// Build the default GS environment packet for a screen model group:
// TEX0 (alpha from the texture switched off), then TEX1 and MIPTBP1 with
// the texture's mip levels, or no mipmapping when it has none.

struct TEX_PIX {
    unsigned long mTex0;            // +0x0
    unsigned char _pad_8[0x18 - 8];
};

class classTEX_HANDLE {
public:
    TEX_PIX mPix[1];
    unsigned long get_tex0(unsigned int no, unsigned int clut);
    unsigned int get_mip_lv(int no);
    unsigned long get_miptbp(int no);
};

struct GS_AD {
    unsigned long data;
    unsigned long addr;
};

struct MD_SCR_GROUP_ENV {
    GS_AD giftag;   // +0x00
    GS_AD tex0;     // +0x10
    GS_AD tex1;     // +0x20
    GS_AD miptbp1;  // +0x30
};

class classMODEL_SCR {
public:
    unsigned char _pad_0[0x8c];
    classTEX_HANDLE *mpTex_handle;  // +0x8c
    void set_group_env_def(MD_SCR_GROUP_ENV *pGroup_env, unsigned int Tex_ofs, unsigned int Clut_ofs);
};

void classMODEL_SCR::set_group_env_def(MD_SCR_GROUP_ENV *pGroup_env, unsigned int Tex_ofs, unsigned int Clut_ofs)
{
    unsigned int Mip_lv;

    pGroup_env->giftag.data = 0x1000000000008003;
    pGroup_env->giftag.addr = 0xe;
    mpTex_handle->mPix[Tex_ofs].mTex0 &= ~0x400000000;
    pGroup_env->tex0.data = mpTex_handle->get_tex0(Tex_ofs, Clut_ofs) & ~0x400000000;
    pGroup_env->tex0.addr = 6;
    if ((Mip_lv = mpTex_handle->get_mip_lv(Tex_ofs)) != 0) {
        pGroup_env->miptbp1.data = mpTex_handle->get_miptbp(Tex_ofs);
        pGroup_env->miptbp1.addr = 0x34;
        pGroup_env->tex1.data = ((unsigned long)Mip_lv << 2) | (0x360 | ((long)-120 << 32));
        pGroup_env->tex1.addr = 0x14;
    } else {
        pGroup_env->miptbp1.data = 0;
        pGroup_env->miptbp1.addr = 0x34;
        pGroup_env->tex1.data = 0x360;
        pGroup_env->tex1.addr = 0x14;
    }
}

#endif
