// Recovered from c_act_atr.cpp: prepare at 0x1d7980, 256 bytes.
// big10 clean C

#ifndef RECOVERED_PREPARE_CPP
#define RECOVERED_PREPARE_CPP

#include "include/vu0.h"

class classOBJ_MODEL {
public:
    unsigned char mFlag;                // +0x00
    unsigned char _pad_1[0x90 - 1];
    sceVu0FVECTOR mPos;                 // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mRot_y;                       // +0xb2
};

struct ACT_ATR_PARAM {
    unsigned char Act_id;
    unsigned char Act_type;
    unsigned char Shape;
    unsigned char Prio;
    unsigned short Flags;
    short Hit_dir_y;
    short Hit_fan_w;
    short Cam_dir_x;
    short Cam_dir_y;
    short Link_door;
    classOBJ_MODEL *pOya_model;
    unsigned int *pPrev;
    unsigned int *pNext;
    float Height;
    sceVu0FVECTOR Cam_pos;
    sceVu0FVECTOR Pos0;
    sceVu0FVECTOR Pos1;
    sceVu0FVECTOR Ofs_Pos;
    signed char Now_message_no;
    signed char Message_id[3];
    unsigned short Icon_id;
    unsigned char Act_kind;
    unsigned char Pl_id;
    unsigned char Mes_type;
    unsigned char mes_pad;
    short Message_id_w[3];
    unsigned char pad8[16];
};

struct ACT_ATR_DATA;

class classACT_ATR {
public:
    int mStatus;
    ACT_ATR_PARAM *mpAct_hit;
    ACT_ATR_PARAM *mpAct_hit_on;
    ACT_ATR_PARAM *mpAct_hit_old;
    ACT_ATR_PARAM *mpAct_hit_trg;
    ACT_ATR_PARAM *mpAct_hit_list[8];
    int mAct_hit_list_num;
    int mAct_hit_sel_no;
    ACT_ATR_DATA *mpData_ptr;
    ACT_ATR_DATA *mpData_src_ptr;
    int pad44[3];
    ACT_ATR_PARAM mAdd_data[64];

    int prepare();
};

extern "C" void Vu0_make_matrix_Y(float (*)[4], short);

int classACT_ATR::prepare()
{
    ACT_ATR_PARAM *pParam;
    classOBJ_MODEL *pOya;
    int i;
    sceVu0FMATRIX mat;
    sceVu0FVECTOR ofs;

    pParam = mAdd_data;
    for (i = 0; i < 64; i++, pParam++) {
        if (pParam->Act_id == 0) {
            continue;
        }
        pOya = pParam->pOya_model;
        if (pOya == 0) {
            continue;
        }
        if (pOya->mFlag & 8) {
            pParam->Act_id = 0;
            continue;
        }
        pParam->Pos0[0] = pOya->mPos[0];
        pParam->Pos0[1] = pOya->mPos[1];
        pParam->Pos0[2] = pOya->mPos[2];
        if (pParam->Shape == 1) {
            Vu0_make_matrix_Y(mat, pOya->mRot_y);
            sceVu0ApplyMatrix(ofs, mat, pParam->Ofs_Pos);
            pParam->Pos0[0] += ofs[0];
            pParam->Pos0[1] += ofs[1];
            pParam->Pos0[2] += ofs[2];
        }
    }
    return 0;
}

#endif
