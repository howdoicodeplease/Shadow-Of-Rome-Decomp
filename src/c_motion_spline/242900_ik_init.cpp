// Recovered from c_motion_spline.cpp: ik_init at 0x242900, 2040 bytes.
// classMOTION_SPLINE::ik_init; switch (jnt_info - 3) for addiu index, case 13/14 flags 4 joints

#ifndef RECOVERED_IK_INIT_CPP
#define RECOVERED_IK_INIT_CPP

#include "include/vu0.h"

struct IK_INFO {
    sceVu0FVECTOR base_pos;        // +0x00
    sceVu0FVECTOR ofs;             // +0x10
    sceVu0FVECTOR end_pos;         // +0x20
    sceVu0FVECTOR end_ofs;         // +0x30
    float len_max;                 // +0x40
    float len_a;                   // +0x44
    float len_b;                   // +0x48
    float len_c;                   // +0x4c
    float len_d;                   // +0x50
    float rot_rate0;               // +0x54
    float rot_rate1;               // +0x58
    float rot_rate2;               // +0x5c
    unsigned int attr;             // +0x60
    int jnt_info;                  // +0x64
    unsigned char jnt0;            // +0x68
    unsigned char jnt1;            // +0x69
    unsigned char jnt2;            // +0x6a
    unsigned char m6b;             // +0x6b
    unsigned char m6c;             // +0x6c
    unsigned char jnt_p1;          // +0x6d
    unsigned char jnt_end_p1;      // +0x6e
    unsigned char main_axis : 4;   // +0x6f
    unsigned char calc_axis : 4;
};

struct MODEL_PARTS {
    unsigned char _pad_0[0xd6];
    unsigned short mFlag;          // +0xd6
    unsigned char _pad_d8[0xe0 - 0xd8];
};

class classMODEL {
public:
    unsigned char _pad_0[0x6c];
    unsigned char * mpOya_tbl;     // +0x6c
    unsigned char * mpJnt_info;    // +0x70
    sceVu0FVECTOR * mpJnt_pos;     // +0x74
    unsigned char _pad_78[0x80 - 0x78];
    MODEL_PARTS * mpParts;         // +0x80
};

class classMOTION_SPLINE {
public:
    void ik_init(classMODEL * pModel, IK_INFO * pInfo, int obj_base, unsigned int attr);
};

void classMOTION_SPLINE::ik_init(classMODEL * pModel, IK_INFO * pInfo, int obj_base, unsigned int attr)
{
    unsigned char jnt_info;
    int obj_base_p1;
    int obj_rot;
    int obj_end;
    int obj_end_p1;
    float len0;
    float len1;

    jnt_info = pModel->mpJnt_info[obj_base];
    // Indexed as jnt_info - 3: retail's jump-table index is an addiu, which a plain switch on the u8 does not give.
    switch (jnt_info - 3) {
    case 3 - 3:
    case 4 - 3:
        obj_rot = obj_base + 1;
        obj_end = obj_base + 2;
        obj_end_p1 = obj_base + 3;
        pModel->mpParts[obj_base].mFlag |= 0x20;
        pModel->mpParts[obj_rot].mFlag |= 0x20;
        pModel->mpParts[obj_end].mFlag |= 0x20;
        len0 = pModel->mpJnt_pos[obj_rot][3];
        len1 = pModel->mpJnt_pos[obj_end][3];
        pInfo->jnt_end_p1 = obj_end_p1;
        sceVu0CopyVector(pInfo->ofs, pModel->mpJnt_pos[obj_rot]);
        pInfo->ofs[3] = 1.0f;
        pInfo->end_ofs[0] = -pModel->mpJnt_pos[obj_end_p1][0];
        pInfo->end_ofs[1] = -pModel->mpJnt_pos[obj_end_p1][1];
        pInfo->end_ofs[2] = -pModel->mpJnt_pos[obj_end_p1][2];
        pInfo->end_ofs[3] = 1.0f;
        pInfo->main_axis = 1;
        pInfo->calc_axis = 2;
        break;
    case 5 - 3:
    case 6 - 3:
        obj_rot = obj_base + 1;
        obj_end = obj_base + 2;
        pModel->mpParts[obj_base].mFlag |= 0x20;
        pModel->mpParts[obj_rot].mFlag |= 0x20;
        pModel->mpParts[obj_end].mFlag |= 0x20;
        len0 = pModel->mpJnt_pos[obj_rot][3];
        len1 = pModel->mpJnt_pos[obj_end][3];
        pInfo->m6c = pModel->mpOya_tbl[obj_base - 1];
        sceVu0CopyVector(pInfo->ofs, pModel->mpJnt_pos[obj_rot]);
        pInfo->ofs[3] = 1.0f;
        pInfo->main_axis = 0;
        pInfo->calc_axis = 2;
        break;
    case 13 - 3:
    case 14 - 3:
        obj_base_p1 = obj_base + 1;
        obj_rot = obj_base + 2;
        obj_end = obj_base + 3;
        pModel->mpParts[obj_base].mFlag |= 0x20;
        pModel->mpParts[obj_base_p1].mFlag |= 0x20;
        pModel->mpParts[obj_rot].mFlag |= 0x20;
        pModel->mpParts[obj_end].mFlag |= 0x20;
        len0 = pModel->mpJnt_pos[obj_base_p1][3];
        len1 = pModel->mpJnt_pos[obj_end][3];
        pInfo->m6c = pModel->mpOya_tbl[obj_base - 1];
        pInfo->jnt_p1 = obj_base_p1;
        sceVu0CopyVector(pInfo->ofs, pModel->mpJnt_pos[obj_base_p1]);
        pInfo->ofs[3] = 1.0f;
        pInfo->main_axis = 0;
        pInfo->calc_axis = 2;
        break;
    case 9 - 3:
    case 10 - 3:
    case 15 - 3:
    case 16 - 3:
        obj_rot = obj_base + 1;
        obj_end = obj_base + 2;
        pModel->mpParts[obj_base].mFlag |= 0x20;
        pModel->mpParts[obj_rot].mFlag |= 0x20;
        pModel->mpParts[obj_end].mFlag |= 0x20;
        len0 = pModel->mpJnt_pos[obj_rot][3];
        len1 = pModel->mpJnt_pos[obj_end][3];
        sceVu0CopyVector(pInfo->ofs, pModel->mpJnt_pos[obj_rot]);
        pInfo->ofs[3] = 1.0f;
        pInfo->main_axis = 1;
        pInfo->calc_axis = 2;
        break;
    case 11 - 3:
    case 12 - 3:
        obj_rot = obj_base + 1;
        obj_end = obj_base + 2;
        pModel->mpParts[obj_base].mFlag |= 0x20;
        pModel->mpParts[obj_rot].mFlag |= 0x20;
        pModel->mpParts[obj_end].mFlag |= 0x20;
        len0 = pModel->mpJnt_pos[obj_rot][3];
        len1 = pModel->mpJnt_pos[obj_end][3];
        sceVu0CopyVector(pInfo->ofs, pModel->mpJnt_pos[obj_rot]);
        pInfo->ofs[3] = 1.0f;
        pInfo->main_axis = 1;
        pInfo->calc_axis = 2;
        break;
    case 17 - 3:
    case 18 - 3:
        obj_rot = obj_base + 1;
        obj_end = obj_base + 2;
        obj_end_p1 = obj_base + 3;
        pModel->mpParts[obj_base].mFlag |= 0x20;
        pModel->mpParts[obj_rot].mFlag |= 0x20;
        pModel->mpParts[obj_end].mFlag |= 0x20;
        len0 = pModel->mpJnt_pos[obj_rot][3];
        len1 = pModel->mpJnt_pos[obj_end][3];
        pInfo->jnt_end_p1 = obj_end_p1;
        sceVu0CopyVector(pInfo->ofs, pModel->mpJnt_pos[obj_rot]);
        pInfo->ofs[3] = 1.0f;
        pInfo->end_ofs[0] = -pModel->mpJnt_pos[obj_end_p1][0];
        pInfo->end_ofs[1] = -pModel->mpJnt_pos[obj_end_p1][1];
        pInfo->end_ofs[2] = -pModel->mpJnt_pos[obj_end_p1][2];
        pInfo->end_ofs[3] = 1.0f;
        pInfo->main_axis = 1;
        pInfo->calc_axis = 2;
        break;
    }
    pInfo->attr = attr;
    pInfo->jnt_info = jnt_info;
    pInfo->jnt0 = obj_base;
    pInfo->jnt1 = obj_rot;
    pInfo->jnt2 = obj_end;
    pInfo->m6b = pModel->mpOya_tbl[obj_base];
    pInfo->len_max = len0 + len1;
    pInfo->len_a = -(len1 * len1) + len0 * len0;
    pInfo->len_c = len0 * len0 + len1 * len1;
    pInfo->len_b = 2.0f * len0;
    pInfo->len_d = 1.0f / (2.0f * len0 * len1);
    if (attr & 0x80) {
        pInfo->rot_rate0 = -1.0f;
        pInfo->rot_rate1 = -1.0f;
    } else {
        pInfo->rot_rate0 = 1.0f;
        pInfo->rot_rate1 = 1.0f;
    }
    if (attr & 0x100) {
        pInfo->rot_rate2 = -1.0f;
    } else {
        pInfo->rot_rate2 = 1.0f;
    }
    sceVu0CopyVector(pInfo->base_pos, pModel->mpJnt_pos[obj_base]);
    pInfo->base_pos[3] = 1.0f;
    sceVu0CopyVector(pInfo->end_pos, pModel->mpJnt_pos[obj_end]);
    pInfo->end_pos[3] = 1.0f;
}

#endif
