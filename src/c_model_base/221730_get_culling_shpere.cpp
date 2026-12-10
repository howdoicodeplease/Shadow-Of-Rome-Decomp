// Recovered from c_model_base.cpp: get_culling_shpere at 0x221730, 184 bytes.
// get_culling_shpere matched (group2)

#ifndef RECOVERED_GET_CULLING_SHPERE_CPP
#define RECOVERED_GET_CULLING_SHPERE_CPP

// classMODEL_BASE::get_culling_shpere at 0x221730 (c_model_base.cpp).

extern "C" void sceVu0ApplyMatrix(float *, float (*)[4], float *);

struct MD_PARTS_WORK {
    unsigned char _pad_0[0x80];
    float * mpSphere;          // +0x80
    unsigned char _pad_84[0x180 - 0x84];
};

struct MOD_PARTS_TBL {
    unsigned char _pad_0[0x29];
    unsigned char mMat_no;     // +0x29
    unsigned char _pad_2a[0x50 - 0x2a];
};

class classMODEL_BASE {
public:
    unsigned char _pad_0[120];
    MOD_PARTS_TBL * mpParts_tbl; // +0x78
    MD_PARTS_WORK * mpParts;     // +0x7c
    unsigned char _pad_80[0x164 - 0x80];
    float (*mpWnmat)[4][4];      // +0x164
    void get_culling_shpere(float * out, unsigned int parts_no);
};

void classMODEL_BASE::get_culling_shpere(float * out, unsigned int parts_no)
{
    MD_PARTS_WORK * pParts;
    MOD_PARTS_TBL * pParts_tbl;
    float * spr;

    pParts = &mpParts[parts_no];
    pParts_tbl = &mpParts_tbl[parts_no];
    spr = (float *)0x70001f00;
    spr[0] = pParts->mpSphere[0];
    spr[1] = pParts->mpSphere[1];
    spr[2] = pParts->mpSphere[2];
    spr[3] = 1.0f;
    sceVu0ApplyMatrix(out, mpWnmat[pParts_tbl->mMat_no], spr);
    out[3] = pParts->mpSphere[3];
}

#endif
