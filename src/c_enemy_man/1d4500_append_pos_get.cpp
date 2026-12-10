// Recovered from c_enemy_man.cpp: append_pos_get at 0x1d4500, 912 bytes.
// append_pos_get

#ifndef RECOVERED_APPEND_POS_GET_CPP
#define RECOVERED_APPEND_POS_GET_CPP

#include "include/vu0.h"

struct SET_POS_INFO {
    unsigned char id;
    unsigned char _pad_1[15];
    sceVu0FVECTOR pos;
};

struct POS_INFO_MAN_WORK {
    unsigned char _pad_0[8];
    int num;
    SET_POS_INFO *pInfo;
};

struct EM_GENERATOR_INFO {
    int id;
    float pos[3];
    float w;
    int _pad_14;
};

struct EM_APPEND_SCHEDULE_TBL {
    short m0;
    short _pad_2;
    short m4;
};

struct POS_OBJ {
    unsigned char _pad_0[0x90];
    float mPos[4];
};

class classENEMY_MAN {
public:
    unsigned char _pad_0[0x240];
    signed char mGen_num;              // +0x240
    unsigned char _pad_241;
    unsigned char mAppend_file_id;     // +0x242
    unsigned char _pad_243[0x24c - 0x243];
    EM_GENERATOR_INFO *mpGen_info;     // +0x24c
    int append_pos_get(float * set_pos, EM_APPEND_SCHEDULE_TBL * pSch);
};

extern unsigned char DAT_004b1d70[] __attribute__((section(".sdata")));
extern float DAT_004d3ab0[4][4];
extern POS_OBJ * DAT_004e6e60;
extern int DAT_004ec270;

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

extern "C" POS_INFO_MAN_WORK * manager_adr_get(void *, int, int, int);
extern "C" float Vu0_distance(float *, float *);

static inline EM_GENERATOR_INFO * gen_info_get(EM_GENERATOR_INFO * pGen, int id)
{
    for (; pGen->id != -1; pGen++) {
        if (pGen->id == id) {
            return pGen;
        }
    }
    return 0;
}

int classENEMY_MAN::append_pos_get(float * set_pos, EM_APPEND_SCHEDULE_TBL * pSch)
{
    POS_INFO_MAN_WORK * pInfo_man;
    SET_POS_INFO * pPos_info;
    SET_POS_INFO * pPos_info2;
    EM_GENERATOR_INFO * pGen_info;
    int i;
    float dis_min;
    float dis;
    sceVu0FVECTOR vec;
    int flag;
    EM_GENERATOR_INFO * pGen_info_near;

    pInfo_man = manager_adr_get(DAT_004b1d70, 23, mAppend_file_id, 0);
    if (!pInfo_man) {
        return 0;
    }
    pPos_info2 = pInfo_man->pInfo;
    pPos_info = 0;
    for (i = 0; i < pInfo_man->num; i++, pPos_info2++) {
        if (pPos_info2->id == pSch->m0) {
            pPos_info = pPos_info2;
        }
    }
    if (!pPos_info) {
        return 0;
    }
    switch (pSch->m4 & 0xff00) {
    case 0:
        sceVu0CopyVector(set_pos, pPos_info->pos);
        break;
    case 0x100:
        pGen_info = gen_info_get(mpGen_info, pSch->m4 & 0xff);
        if (!pGen_info) {
            return 0;
        }
        set_pos[0] = pGen_info->pos[0];
        set_pos[1] = pGen_info->pos[1];
        set_pos[2] = pGen_info->pos[2];
        break;
    case 0x200:
        pGen_info = gen_info_get(mpGen_info, (unsigned int)RAND_STEP() % mGen_num);
        if (!pGen_info) {
            return 0;
        }
        set_pos[0] = pGen_info->pos[0];
        set_pos[1] = pGen_info->pos[1];
        set_pos[2] = pGen_info->pos[2];
        break;
    case 0x300:
    case 0x400:
        pGen_info = mpGen_info;
        pGen_info_near = 0;
        dis_min = 3.4028235e38f;
        for (i = 0; i < mGen_num; i++, pGen_info++) {
            vec[0] = pGen_info->pos[0];
            vec[1] = pGen_info->pos[1];
            vec[2] = pGen_info->pos[2];
            vec[3] = 0.0f;
            dis = Vu0_distance(DAT_004e6e60->mPos, vec);
            flag = 0;
            if ((pSch->m4 & 0xff00) == 0x400) {
                vec[3] = pGen_info->w;
                if (!(Vu0ViewClipFlagNeg(DAT_004d3ab0, vec) & 0xf0)) {
                    flag = 1;
                }
            }
            if (!flag && dis < dis_min) {
                dis_min = dis;
                pGen_info_near = pGen_info;
            }
        }
        if (!pGen_info_near) {
            return 0;
        }
        set_pos[0] = pGen_info_near->pos[0];
        set_pos[1] = pGen_info_near->pos[1];
        set_pos[2] = pGen_info_near->pos[2];
        break;
    default:
        return 0;
    }
    return 1;
}

#endif
