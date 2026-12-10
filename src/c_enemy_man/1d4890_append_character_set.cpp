// Recovered from c_enemy_man.cpp: append_character_set at 0x1d4890, 1700 bytes.
// append_character_set

// append_character_set at 0x1d4890, 1700 bytes.

#ifndef RECOVERED_APPEND_CHARACTER_SET_CPP
#define RECOVERED_APPEND_CHARACTER_SET_CPP

#include "include/vu0.h"

struct SET_POS_INFO {
    unsigned char no;               // +0x00
    signed char set_no;             // +0x01
    short m2;                       // +0x02
    unsigned char m4;               // +0x04
    unsigned char pad5[0xa - 5];
    short dir;                      // +0x0a
    unsigned char padc[0x10 - 0xc];
    sceVu0FVECTOR pos;              // +0x10
};

struct ENEMY_SET_INFO {
    unsigned char no;               // +0x00
    unsigned char pad1[0xc - 1];
    unsigned char kind;             // +0x0c
    unsigned char padd[0x90 - 0xd];
};

struct ENEMY_SET_HEAD {
    int num;
    unsigned char pad4[0x10 - 4];
    ENEMY_SET_INFO info[1];
};

struct POS_INFO_MAN_WORK {
    unsigned char pad0[8];
    int pos_num;                    // +0x08
    SET_POS_INFO *pPos;             // +0x0c
    ENEMY_SET_HEAD *pSet;           // +0x10
};

struct EM_GENERATOR_INFO {
    int no;                         // +0x00
    float pos[3];                   // +0x04
    float rad;                      // +0x10
    short dir;                      // +0x14
    unsigned char pad16[2];
};

struct EM_APPEND_SCHEDULE_TBL {
    short no;                       // +0x00
    unsigned char pad2[2];
    short type;                     // +0x04
    signed char open;               // +0x06
};

class classEMNPC_CORE {
public:
    unsigned char mFlag;            // +0x00
    unsigned char pad1[0x90 - 1];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char pada0[0x390 - 0xa0];
    sceVu0FVECTOR mSet_pos;         // +0x390
};

class classCHARACTER {
public:
    unsigned char pad0[0x12];
    unsigned char mFile_id;         // +0x12
};

class classEMNPC_UNIT {
public:
    unsigned char mFlag;            // +0x00
    unsigned char pad1[5];
    unsigned short mFlag6;          // +0x06
    unsigned char pad8[0x44 - 8];
    int mArea;                      // +0x44
    unsigned char pad48[0x6cc - 0x48];
    signed char m6cc;               // +0x6cc
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST *next;
    void *pWork;
};

class classENEMY_MAN {
public:
    unsigned char pad0[0x240];
    signed char mGenerator_num;     // +0x240
    unsigned char pad241;
    unsigned char mAppend_file_id;  // +0x242
    unsigned char pad243[2];
    signed char mUnit_mode;         // +0x245
    unsigned char pad246[0x24c - 0x246];
    EM_GENERATOR_INFO *mpGenerator_info; // +0x24c
    unsigned char pad250[0x34c - 0x250];
    int m34c[6];                    // +0x34c
    int m364[6];                    // +0x364
    classCHARACTER * append_character_set(EM_APPEND_SCHEDULE_TBL * pSch);
};

extern int DAT_004b1d70 __attribute__((section(".sdata")));
extern float DAT_004d3ab0[4][4];
extern int DAT_00526aa0;
extern WORK_MAN_LIST *DAT_00526aa4;
extern WORK_MAN_LIST *DAT_00526aa8;
extern WORK_MAN_LIST *DAT_004e69e8;
extern classEMNPC_CORE *DAT_004e6e60;
extern unsigned short DAT_004be2e8;
extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" POS_INFO_MAN_WORK * manager_adr_get(void *, int, int, int);
extern "C" float Vu0_distance(float *, float *);
extern "C" classCHARACTER * character_set(classENEMY_MAN *, int, ENEMY_SET_INFO *, float *, short, int, int);
extern "C" classEMNPC_UNIT * unit_set(classENEMY_MAN *, int, ENEMY_SET_INFO *, float *, short, int, int, int);
extern "C" void enemy_init_move(void *);
extern "C" void npc_init_move(void *);
extern "C" void * unit_change_model(classENEMY_MAN *, classEMNPC_UNIT *);
extern "C" void generator_door_open(classENEMY_MAN *, EM_GENERATOR_INFO *, int);

inline EM_GENERATOR_INFO *gen_search(EM_GENERATOR_INFO *p, int no)
{
    for (; p->no != -1; p++) {
        if (p->no == no) return p;
    }
    return 0;
}

inline ENEMY_SET_INFO *set_info_search(POS_INFO_MAN_WORK *pMan, int no)
{
    ENEMY_SET_INFO *p;
    int i;
    if (!pMan->pSet) return 0;
    p = pMan->pSet->info;
    for (i = 0; i < pMan->pSet->num; i++, p++) {
        if (p->no == no) return p;
    }
    return 0;
}

classCHARACTER * classENEMY_MAN::append_character_set(EM_APPEND_SCHEDULE_TBL * pSch)
{
    POS_INFO_MAN_WORK * pInfo_man;
    SET_POS_INFO * pPos_info;
    SET_POS_INFO * pPos_info2;
    ENEMY_SET_INFO * pSet_info;
    EM_GENERATOR_INFO * pGen_info;
    classEMNPC_CORE * pEm;
    classEMNPC_UNIT * pUnit;
    WORK_MAN_LIST * pList;
    sceVu0FVECTOR set_pos;
    sceVu0FVECTOR vec;
    int set_dir;
    int i;
    float rad;
    int open_req;
    float dis_min;
    float dis;
    int flag;
    EM_GENERATOR_INFO * pGen_info_near;

    pGen_info = 0;
    pInfo_man = manager_adr_get(&DAT_004b1d70, 23, mAppend_file_id, 0);
    if (!pInfo_man) return 0;
    pPos_info = 0;
    pPos_info2 = pInfo_man->pPos;
    for (i = 0; i < pInfo_man->pos_num; i++, pPos_info2++) {
        if (pPos_info2->no == pSch->no) pPos_info = pPos_info2;
    }
    if (!pPos_info) return 0;
    switch (pSch->type & 0xff00) {
    case 0:
        sceVu0CopyVector(set_pos, pPos_info->pos);
        rad = 100.0f;
        set_dir = pPos_info->dir;
        break;
    case 0x100:
        pGen_info = gen_search(mpGenerator_info, pSch->type & 0xff);
        if (!pGen_info) return 0;
        set_pos[0] = pGen_info->pos[0];
        set_pos[1] = pGen_info->pos[1];
        set_pos[2] = pGen_info->pos[2];
        set_dir = pGen_info->dir;
        rad = pGen_info->rad;
        break;
    case 0x200:
        pGen_info = gen_search(mpGenerator_info, RAND_STEP() % mGenerator_num);
        if (!pGen_info) return 0;
        set_pos[0] = pGen_info->pos[0];
        set_pos[1] = pGen_info->pos[1];
        set_pos[2] = pGen_info->pos[2];
        set_dir = pGen_info->dir;
        rad = pGen_info->rad;
        break;
    case 0x300:
    case 0x400:
        pGen_info = mpGenerator_info;
        pGen_info_near = 0;
        dis_min = 3.4028235e38f;
        for (i = 0; i < mGenerator_num; i++, pGen_info++) {
            vec[0] = pGen_info->pos[0];
            vec[1] = pGen_info->pos[1];
            vec[2] = pGen_info->pos[2];
            vec[3] = 0.0f;
            dis = Vu0_distance(DAT_004e6e60->mPos, vec);
            flag = 0;
            if ((pSch->type & 0xff00) == 0x400) {
                vec[3] = pGen_info->rad;
                if (!(Vu0ViewClipFlagNeg(DAT_004d3ab0, vec) & 0xf0)) flag = 1;
            }
            if (!flag && dis < dis_min) {
                dis_min = dis;
                pGen_info_near = pGen_info;
            }
        }
        if (!pGen_info_near) return 0;
        set_pos[0] = pGen_info_near->pos[0];
        set_pos[1] = pGen_info_near->pos[1];
        set_pos[2] = pGen_info_near->pos[2];
        set_dir = pGen_info_near->dir;
        rad = pGen_info_near->rad;
        pGen_info = pGen_info_near;
        break;
    default:
        return 0;
    }
    pList = DAT_004e69e8;
    while (pList) {
        pEm = (classEMNPC_CORE *)pList->pWork;
        pList = pList->next;
        if (pEm->mFlag & 8) continue;
        if (pEm->mFlag & 4) Vu0CopyVectorMove(vec, pEm->mPos);
        else Vu0CopyVectorMove(vec, pEm->mSet_pos);
        if (Vu0_distance(set_pos, vec) < rad) return 0;
    }
    pSet_info = set_info_search(pInfo_man, pPos_info->set_no);
    if (!pSet_info) return 0;
    open_req = 0;
    if (!mUnit_mode) {
        pEm = (classEMNPC_CORE *)character_set(this, pSch->no, pSet_info, set_pos, set_dir, pPos_info->m2 - 1, pPos_info->m4);
        if (pEm) {
            ((classCHARACTER *)pEm)->mFile_id = mAppend_file_id;
            if (m364[pSet_info->kind]) m364[pSet_info->kind]--;
            if (m34c[pSet_info->kind]) m34c[pSet_info->kind]--;
            open_req = 1;
        }
    } else {
        if (unit_set(this, pSch->no, pSet_info, set_pos, set_dir, DAT_004be2e8, pPos_info->m2 - 1, pPos_info->m4)) {
            enemy_init_move(&DAT_00526aa0);
            npc_init_move(&DAT_00526aa0);
            pList = DAT_00526aa8;
            while (pList) {
                pUnit = (classEMNPC_UNIT *)pList->pWork;
                pList = pList->next;
                if (pUnit->mArea == DAT_004be2e8 && pUnit->m6cc != 1 && (pUnit->mFlag6 & 4) && !(pUnit->mFlag & 8))
                    unit_change_model(this, pUnit);
            }
            pList = DAT_00526aa4;
            while (pList) {
                pUnit = (classEMNPC_UNIT *)pList->pWork;
                pList = pList->next;
                if (pUnit->mArea == DAT_004be2e8 && pUnit->m6cc != 1 && (pUnit->mFlag6 & 4) && !(pUnit->mFlag & 8))
                    unit_change_model(this, pUnit);
            }
            open_req = 1;
        }
    }
    if (open_req && pGen_info) generator_door_open(this, pGen_info, pSch->open);
    return (classCHARACTER *)pEm;
}

#endif
