// Recovered from c_act_atr.cpp: hit_set at 0x1d7f90, 284 bytes.

// Recovered from c_act_atr.cpp: classACT_ATR::hit_set at 0x1d7f90, 284 bytes.
// Takes the first free added action-attribute slot (of 64), clears it and
// fills in a sphere hit: id, type, kind, direction and fan width, position,
// radius (in Pos1.w), flags and the optional camera position. Returns the
// slot, or 0 when all are in use.

#ifndef RECOVERED_HIT_SET_CPP
#define RECOVERED_HIT_SET_CPP

#include "include/vu0.h"

class classOBJ_MODEL;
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

    ACT_ATR_PARAM *hit_set(unsigned char id, unsigned char type, float *pos, float size,
                           short hit_dir, short hit_fan, unsigned short flags, void *pCam,
                           unsigned char kind);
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

ACT_ATR_PARAM *classACT_ATR::hit_set(unsigned char id, unsigned char type, float *pos, float size,
                                     short hit_dir, short hit_fan, unsigned short flags, void *pCam,
                                     unsigned char kind)
{
    ACT_ATR_PARAM *pAa;

    if ((pAa = add_data_get()) != 0) {
        pAa->Act_id = id;
        pAa->Act_type = type;
        pAa->Act_kind = kind;
        pAa->Shape = 0;
        pAa->Prio = 0;
        pAa->Flags = 0;
        pAa->Hit_dir_y = hit_dir;
        pAa->Hit_fan_w = hit_fan;
        sceVu0CopyVector(pAa->Pos0, pos);
        pAa->Pos1[3] = size;
        pAa->Flags = flags;
        if (pCam != 0) {
            sceVu0CopyVector(pAa->Cam_pos, (float *)pCam);
        }
    }
    return pAa;
}

#endif
