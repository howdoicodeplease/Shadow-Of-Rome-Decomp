// Recovered from c_efc02.cpp: Set_single_obj_package_effect at 0x190a90, 1016 bytes.
// group2: Set_single_obj_package_effect, built on the Set_single_package_effect sibling

// Recovered from c_efc02.cpp: Set_single_obj_package_effect at 0x190a90, 1016 bytes.
// Starts one packaged effect attached to an object model: without a model it
// falls back to Set_single_package_effect_pos; otherwise it asks the effect
// system for the effect, normalises the connect/generate/position bits of
// Calc_flag, links the model (and its matrix for connect types 1 and 3),
// stores the offset, then runs the init for the entry type.

#ifndef RECOVERED_SET_SINGLE_OBJ_PACKAGE_EFFECT_CPP
#define RECOVERED_SET_SINGLE_OBJ_PACKAGE_EFFECT_CPP

#include "include/vu0.h"

struct EFC_SET_DATA {
    unsigned char mNo;                  // +0x0
    unsigned char mGroup;               // +0x1
    unsigned char mType;                // +0x2
};

struct EFC_SET_DATA_STAND;
struct EFC_SET_DATA_GENERATOR;
struct EFC_SET_DATA_POLYGON;
struct EFC_SET_DATA_PARTICLE;

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x3c];
    void *mpMat;                        // +0x3c
    unsigned char _pad_40[0x324 - 0x40];
    void *mpMat2;                       // +0x324
};

class classEFFECT {
public:
    unsigned char _pad_0[0x10];
    unsigned short mFlag;               // +0x10
    unsigned char _pad_12[0x3c - 0x12];
    void *mpMat;                        // +0x3c
    classOBJ_MODEL *mpObj;              // +0x40
    unsigned char _pad_44[0x70 - 0x44];
    float mOfs[4] __attribute__((aligned(16))); // +0x70
    unsigned char _pad_80[0x94 - 0x80];
    unsigned char mMat_no;              // +0x94
    unsigned char mCalc_flag;           // +0x95
    unsigned char _pad_96[0xa4 - 0x96];
    unsigned char mGen_mat_no;          // +0xa4
    unsigned char mGen_calc_flag;       // +0xa5
    unsigned char _pad_a6[2];
    unsigned char mPrt_mat_no;          // +0xa8
    unsigned char mPrt_calc_flag;       // +0xa9
};

class classEFC_SYS_COMMON {
public:
    classEFFECT *call(unsigned long id);
};

class classEFC_SET_STAND {
public:
    void efc_set_stand_init_event(EFC_SET_DATA_STAND *);
    void efc_set_stand_init_area(EFC_SET_DATA_STAND *);
    void efc_set_stand_init(EFC_SET_DATA_STAND *);
    void efc_set_polyline_init_event(EFC_SET_DATA_STAND *);
    void efc_set_polyline_init_area(EFC_SET_DATA_STAND *);
    void efc_set_polyline_init(EFC_SET_DATA_STAND *);
};

class classEFC_SET_GENERATOR_MAIN {
public:
    void efc_set_generator_main_init(EFC_SET_DATA_GENERATOR *);
};

class classEFC_SET_POLYGON {
public:
    void efc_set_polygon_init_event(EFC_SET_DATA_POLYGON *);
    void efc_set_polygon_init_area(EFC_SET_DATA_POLYGON *);
    void efc_set_polygon_init(EFC_SET_DATA_POLYGON *);
};

class classEFC_SET_PARTICLE {
public:
    void efc_set_particle_init(EFC_SET_DATA_PARTICLE *);
};

extern classEFC_SYS_COMMON DAT_004e7490;

classEFFECT *Set_single_package_effect_pos(EFC_SET_DATA *pData, unsigned int Attr, float *Pos);

classEFFECT *Set_single_obj_package_effect(EFC_SET_DATA *pData, classOBJ_MODEL *pObj, float *Ofs, unsigned char Mat_no, unsigned char Calc_flag, unsigned int Attr)
{
    classEFFECT *pEfc;
    unsigned char tofs;
    unsigned char con_type;
    unsigned char gen_type;
    unsigned char pos_type;

    if (pData->mType > 12)
        return 0;
    if (Attr & 2)
        tofs = 32;
    else if (Attr & 1)
        tofs = 16;
    else
        tofs = 0;
    if (!pObj)
        return Set_single_package_effect_pos(pData, Attr, Ofs);
    if ((pEfc = DAT_004e7490.call((((unsigned long)Attr & 0xffffffff) << 32) |
                                  ((unsigned long)pData->mNo | ((unsigned long)pData->mGroup << 8) | 0x20000 |
                                   (((unsigned long)(pData->mType + tofs) & 0xff) << 24)))) == 0)
        return 0;
    con_type = Calc_flag & 3;
    gen_type = (Calc_flag >> 2) & 3;
    pos_type = (Calc_flag >> 4) & 3;
    if (con_type == 2 && gen_type == 3)
        gen_type = 2;
    if (!Ofs && pos_type == 0)
        pos_type = 2;
    Calc_flag = (Calc_flag & 0xc0) | (((pos_type & 3) << 4) | ((con_type & 3) | ((gen_type & 3) << 2)));
    pEfc->mpObj = pObj;
    switch (con_type) {
    case 1:
        pEfc->mpMat = pObj->mpMat2;
        break;
    case 3:
        pEfc->mpMat = pObj->mpMat;
        break;
    default:
        pEfc->mpMat = 0;
        break;
    }
    if (Ofs) {
        sceVu0CopyVector(pEfc->mOfs, Ofs);
        pEfc->mOfs[3] = pos_type == 0 ? 1.0f : 0.0f;
    }
    switch (pData->mType) {
    case 0:
        pEfc->mMat_no = Mat_no;
        pEfc->mCalc_flag = Calc_flag;
        if (tofs == 32)
            ((classEFC_SET_STAND *)pEfc)->efc_set_stand_init_event((EFC_SET_DATA_STAND *)pData);
        else if (tofs == 16)
            ((classEFC_SET_STAND *)pEfc)->efc_set_stand_init_area((EFC_SET_DATA_STAND *)pData);
        else
            ((classEFC_SET_STAND *)pEfc)->efc_set_stand_init((EFC_SET_DATA_STAND *)pData);
        break;
    case 1:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        pEfc->mGen_mat_no = Mat_no;
        pEfc->mGen_calc_flag = Calc_flag;
        ((classEFC_SET_GENERATOR_MAIN *)pEfc)->efc_set_generator_main_init((EFC_SET_DATA_GENERATOR *)pData);
        break;
    case 2:
        pEfc->mMat_no = Mat_no;
        pEfc->mCalc_flag = Calc_flag;
        if (tofs == 32)
            ((classEFC_SET_POLYGON *)pEfc)->efc_set_polygon_init_event((EFC_SET_DATA_POLYGON *)pData);
        else if (tofs == 16)
            ((classEFC_SET_POLYGON *)pEfc)->efc_set_polygon_init_area((EFC_SET_DATA_POLYGON *)pData);
        else
            ((classEFC_SET_POLYGON *)pEfc)->efc_set_polygon_init((EFC_SET_DATA_POLYGON *)pData);
        break;
    case 3:
        pEfc->mMat_no = Mat_no;
        pEfc->mCalc_flag = Calc_flag;
        if (tofs == 32)
            ((classEFC_SET_STAND *)pEfc)->efc_set_polyline_init_event((EFC_SET_DATA_STAND *)pData);
        else if (tofs == 16)
            ((classEFC_SET_STAND *)pEfc)->efc_set_polyline_init_area((EFC_SET_DATA_STAND *)pData);
        else
            ((classEFC_SET_STAND *)pEfc)->efc_set_polyline_init((EFC_SET_DATA_STAND *)pData);
        break;
    case 4:
        pEfc->mPrt_mat_no = Mat_no;
        pEfc->mPrt_calc_flag = Calc_flag;
        ((classEFC_SET_PARTICLE *)pEfc)->efc_set_particle_init((EFC_SET_DATA_PARTICLE *)pData);
        break;
    default:
        pEfc->mFlag |= 0x8000;
        return 0;
    }
    return pEfc;
}

#endif
