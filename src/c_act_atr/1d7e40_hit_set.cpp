// Recovered from c_act_atr.cpp: hit_set at 0x1d7e40, 336 bytes.

#ifndef RECOVERED_HIT_SET_CPP
#define RECOVERED_HIT_SET_CPP

// Recovered from c_act_atr.cpp: classACT_ATR::hit_set at 0x1d7e40, 336 bytes.
// Model-attached hit: takes the first free added action-attribute slot,
// clears it and fills in a shape-1 hit at the owner model's position (with
// the direction in Pos0.w), the second point pos1, and the offset (or a
// default camera position when there is none). Returns the slot; with no
// owner model the result is undefined, as in retail.

#ifndef RECOVERED_HIT_SET_1D7E40_CPP
#define RECOVERED_HIT_SET_1D7E40_CPP

#include "include/vu0.h"

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;         // +0x90
};
struct ACT_ATR_DATA;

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

    ACT_ATR_PARAM *hit_set(unsigned char id, unsigned char type, classOBJ_MODEL *pOya,
                           float *pos1, void *pOfs, short dir, short hit_dir, short hit_fan,
                           unsigned short flags);
};

extern classACT_ATR Act_atr;
extern "C" void *memset(void *, int, unsigned int);

static inline ACT_ATR_PARAM *add_data_get(void)
{
    ACT_ATR_PARAM *pAa = Act_atr.mAdd_data;
    int i;
    for (i = 0; i < 64; pAa++, i++) {
        if (pAa->Act_id == 0) {
            memset(pAa, 0, sizeof(ACT_ATR_PARAM));
            return pAa;
        }
    }
    return 0;
}

ACT_ATR_PARAM *classACT_ATR::hit_set(unsigned char id, unsigned char type, classOBJ_MODEL *pOya,
                                     float *pos1, void *pOfs, short dir, short hit_dir,
                                     short hit_fan, unsigned short flags)
{
    ACT_ATR_PARAM *pAa;

    if (pOya != 0) {
        if ((pAa = add_data_get()) != 0) {
            pAa->Act_id = id;
            pAa->Act_type = type;
            pAa->Shape = 1;
            pAa->Prio = 0;
            pAa->Flags = 0;
            pAa->Hit_dir_y = hit_dir;
            pAa->Hit_fan_w = hit_fan;
            sceVu0CopyVector(pAa->Pos0, pOya->mPos);
            ((int *)pAa->Pos0)[3] = dir;
            sceVu0CopyVector(pAa->Pos1, pos1);
            if (pOfs != 0) {
                sceVu0CopyVector(pAa->Ofs_Pos, (float *)pOfs);
            } else {
                pAa->Cam_pos[0] = 0.0f;
                pAa->Cam_pos[1] = 0.0f;
                pAa->Cam_pos[2] = 0.0f;
                pAa->Cam_pos[3] = 1.0f;
            }
            pAa->pOya_model = pOya;
            pAa->Flags = flags;
        }
    }
    return pAa;
}

#endif

#endif
