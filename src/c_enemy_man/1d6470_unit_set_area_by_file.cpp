// Recovered from c_enemy_man.cpp: unit_set_area_by_file at 0x1d6470, 752 bytes.
// set_info_search + unit_change_model_check inlines

// classENEMY_MAN::unit_set_area_by_file at 0x1d6470, 752 bytes.

#ifndef RECOVERED_UNIT_SET_AREA_BY_FILE_CPP
#define RECOVERED_UNIT_SET_AREA_BY_FILE_CPP

#include "include/vu0.h"

class classPOS_INFO_MAN;

struct ENEMY_SET_INFO {
    unsigned char info_id;          // +0x00
    unsigned char pad1[0x90 - 1];
};

struct ENEMY_SET_HEAD {
    int num;
    unsigned char pad4[0x10 - 4];
    ENEMY_SET_INFO info[1];
};

struct SET_POS_INFO {
    unsigned char set_no;           // +0x00
    signed char info_no;            // +0x01
    short msg_no;                   // +0x02
    unsigned char sub_type;         // +0x04
    signed char reserved_em[2];
    signed char remark;             // +0x07
    short dir_x;                    // +0x08
    short dir_y;                    // +0x0a
    short dir_z;
    short dir_w;
    sceVu0FVECTOR pos;              // +0x10
};

struct POS_INFO_MAN_WORK {
    unsigned char pad0[8];
    int pos_info_num;               // +0x08
    SET_POS_INFO *pPos_info_adr;    // +0x0c
    ENEMY_SET_HEAD *pAppend_info_adr; // +0x10
};

class classEMNPC_UNIT {
public:
    unsigned char mBe_flag;         // +0x00
    unsigned char _pad_1[5];
    unsigned short mWork_status;    // +0x06
    unsigned char _pad_8[0x44 - 8];
    unsigned int mArea;             // +0x44
    unsigned char _pad_48[0x6cc - 0x48];
    signed char m6cc;               // +0x6cc
};

struct UNIT_LIST {
    UNIT_LIST *pNext;
    classEMNPC_UNIT *pUnit;
};

class classWORLD_UNIT_MAN {
public:
    unsigned char _pad_0[4];
    UNIT_LIST *mpNpc_list;          // +0x4
    UNIT_LIST *mpEnemy_list;        // +0x8
};

class classENEMY_MAN {
public:
    unsigned char _pad_0[0x2c];
    unsigned int mArea_file_flag[16]; // +0x2c
    int unit_set_area_by_file(int file_id, int area_no, int flag);
    void unit_change_model_check(void);
};

extern classPOS_INFO_MAN DAT_004b1d70 __attribute__((section(".sdata")));
extern unsigned char DAT_004be304;
extern unsigned short DAT_004be2e8;
extern classWORLD_UNIT_MAN DAT_00526aa0;

extern "C" POS_INFO_MAN_WORK *manager_adr_get(classPOS_INFO_MAN *, int, int, int);
extern "C" classEMNPC_UNIT *unit_set(classENEMY_MAN *, int, ENEMY_SET_INFO *, float *, int, int, int, int);
extern "C" void enemy_init_move(classWORLD_UNIT_MAN *);
extern "C" void npc_init_move(classWORLD_UNIT_MAN *);
extern "C" void *unit_change_model(classENEMY_MAN *, classEMNPC_UNIT *);

inline ENEMY_SET_INFO *set_info_search(POS_INFO_MAN_WORK *pMan, int no)
{
    ENEMY_SET_INFO *p;
    int i;

    if (!pMan->pAppend_info_adr) return 0;
    p = pMan->pAppend_info_adr->info;
    for (i = 0; i < pMan->pAppend_info_adr->num; i++, p++) {
        if (p->info_id == no) return p;
    }
    return 0;
}

inline void classENEMY_MAN::unit_change_model_check(void)
{
    UNIT_LIST *pList;
    classEMNPC_UNIT *pUnit;

    pList = DAT_00526aa0.mpEnemy_list;
    while (pList) {
        pUnit = pList->pUnit;
        pList = pList->pNext;
        if (pUnit->mArea == DAT_004be2e8 && pUnit->m6cc != 1 &&
            (pUnit->mWork_status & 4) && !(pUnit->mBe_flag & 8)) {
            unit_change_model(this, pUnit);
        }
    }
    pList = DAT_00526aa0.mpNpc_list;
    while (pList) {
        pUnit = pList->pUnit;
        pList = pList->pNext;
        if (pUnit->mArea == DAT_004be2e8 && pUnit->m6cc != 1 &&
            (pUnit->mWork_status & 4) && !(pUnit->mBe_flag & 8)) {
            unit_change_model(this, pUnit);
        }
    }
}

int classENEMY_MAN::unit_set_area_by_file(int file_id, int area_no, int flag)
{
    POS_INFO_MAN_WORK *pInfo_man;
    SET_POS_INFO *pPos_info;
    int i;

    if (area_no < 0) {
        area_no = DAT_004be2e8;
    }
    if (flag > 0 && ((mArea_file_flag[area_no & 0xf] & (1 << file_id)) != 0) != 0) {
        return 0;
    }
    pInfo_man = manager_adr_get(&DAT_004b1d70, 24, file_id, area_no & 0xf);
    if (!pInfo_man) {
        pInfo_man = manager_adr_get(&DAT_004b1d70, 23, file_id, DAT_004be304 + 1);
        if (!pInfo_man) {
            pInfo_man = manager_adr_get(&DAT_004b1d70, 23, file_id, 0);
            if (!pInfo_man) {
                return 0;
            }
        }
    }
    pPos_info = pInfo_man->pPos_info_adr;
    for (i = 0; i < pInfo_man->pos_info_num; i++, pPos_info++) {
        ENEMY_SET_INFO *pSet_info = set_info_search(pInfo_man, pPos_info->info_no);
        if (pSet_info && !pPos_info->remark) {
            unit_set(this, pPos_info->set_no, pSet_info, pPos_info->pos, pPos_info->dir_y,
                     (DAT_004be2e8 & 0xfff0) | (area_no & 0xf), pPos_info->msg_no - 1, pPos_info->sub_type);
        }
    }
    if (flag > 0) {
        mArea_file_flag[area_no & 0xf] |= 1 << file_id;
    }
    enemy_init_move(&DAT_00526aa0);
    npc_init_move(&DAT_00526aa0);
    unit_change_model_check();
    return 1;
}

#endif
