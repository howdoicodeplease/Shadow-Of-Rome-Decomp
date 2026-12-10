// Recovered from c_enemy_man.cpp: enemy_set_by_file at 0x1d6cc0, 360 bytes.
// enemy_set_by_file: om_set_by_file sibling, set_info_search inline

#ifndef RECOVERED_ENEMY_SET_BY_FILE_CPP
#define RECOVERED_ENEMY_SET_BY_FILE_CPP

// classENEMY_MAN::enemy_set_by_file (0x1d6cc0): places the enemies listed
// in a position file. It takes the file's list for the current stage
// variant, or the base one, and for each placement that names a known
// enemy type and is not turned off it creates the character and tags it
// with the file id. Always returns 0.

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

class classEMNPC_CORE {
public:
    unsigned char pad0[0x12];
    unsigned char mFile_id;         // +0x12
};

class classENEMY_MAN {
public:
    int enemy_set_by_file(int file_id);
};

extern classPOS_INFO_MAN DAT_004b1d70 __attribute__((section(".sdata")));
extern unsigned char DAT_004be304;

extern "C" POS_INFO_MAN_WORK *manager_adr_get(classPOS_INFO_MAN *, int, int, int);
extern "C" classEMNPC_CORE *character_set(classENEMY_MAN *, int, ENEMY_SET_INFO *, float *, int, int, int);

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

int classENEMY_MAN::enemy_set_by_file(int file_id)
{
    POS_INFO_MAN_WORK *pInfo_man;
    SET_POS_INFO *pPos_info;
    classEMNPC_CORE *pEm;
    int i;

    pInfo_man = manager_adr_get(&DAT_004b1d70, 23, file_id, DAT_004be304 + 1);
    if (!pInfo_man) {
        pInfo_man = manager_adr_get(&DAT_004b1d70, 23, file_id, 0);
        if (!pInfo_man) {
            return 0;
        }
    }
    pPos_info = pInfo_man->pPos_info_adr;
    for (i = 0; i < pInfo_man->pos_info_num; i++, pPos_info++) {
        ENEMY_SET_INFO *pSet_info = set_info_search(pInfo_man, pPos_info->info_no);
        if (pSet_info && !pPos_info->remark) {
            pEm = character_set(this, pPos_info->set_no, pSet_info, pPos_info->pos,
                                pPos_info->dir_y, pPos_info->msg_no - 1, pPos_info->sub_type);
            if (pEm) {
                pEm->mFile_id = file_id;
            }
        }
    }
    return 0;
}

#endif
