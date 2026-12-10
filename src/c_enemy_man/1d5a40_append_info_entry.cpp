// Recovered from c_enemy_man.cpp: append_info_entry at 0x1d5a40, 764 bytes.
// big10 clean C

#ifndef RECOVERED_APPEND_INFO_ENTRY_CPP
#define RECOVERED_APPEND_INFO_ENTRY_CPP

// append_info_entry at 0x1d5a40: take an append table, count the generators and
// the positions each schedule entry uses per group.

struct SET_POS_INFO {
    unsigned char id;           // +0x0
    signed char grp_id;         // +0x1
    unsigned char _pad_2[5];
    signed char off;            // +0x7
    unsigned char _pad_8[24];
};

struct POS_GRP_INFO {
    unsigned char id;           // +0x0
    unsigned char _pad_1[11];
    unsigned char grp;          // +0xc
    unsigned char _pad_d[131];
};

struct POS_GRP_HEAD {
    int num;
    int _pad_4[3];
};

struct POS_INFO_MAN_WORK {
    unsigned char _pad_0[8];
    int num;                    // +0x8
    SET_POS_INFO *pInfo;        // +0xc
    POS_GRP_HEAD *pGrp;         // +0x10
};

struct EM_GENERATOR_INFO {
    int id;
    float pos[3];
    float w;
    int _pad_14;
};

struct EM_APPEND_SCHEDULE_TBL {
    short no;
    short grp;
    short m4;
    short _pad_6;
};

struct EM_APPEND_INFO {
    signed char type;                       // +0x0
    unsigned char _pad_1[3];
    unsigned char file_id[4];               // +0x4
    signed char room_limit_num;             // +0x8
    signed char scene_no;                   // +0x9
    unsigned char _pad_a[2];
    EM_APPEND_SCHEDULE_TBL *pSchedule[4];   // +0xc
    EM_GENERATOR_INFO *pGen_info;           // +0x1c
};

class classENEMY_MAN {
public:
    unsigned char _pad_0[0x240];
    signed char mGenerator_num;             // +0x240
    signed char mAppend_type;               // +0x241
    unsigned char mAppend_file_id;          // +0x242
    signed char mRoom_limit_num;            // +0x243
    signed char mAppend_scene_no;           // +0x244
    signed char mAppend_world_flag;         // +0x245
    unsigned char _pad_246[6];
    EM_GENERATOR_INFO *mpGenerator_info;    // +0x24c
    EM_APPEND_SCHEDULE_TBL *mpSchedule;     // +0x250
    unsigned int mAppend_set_flag;          // +0x254
    unsigned int mAppend_set_req_flag;      // +0x258
    unsigned int mAppend_grp_flag[6];       // +0x25c
    unsigned char _pad_274[0x334 - 0x274];
    int mAppend_num[6];                     // +0x334
    int mAppend_rest_num[6];                // +0x34c
    void append_info_entry(struct EM_APPEND_INFO *pInfo);
};

extern unsigned char DAT_004b1d70[] __attribute__((section(".sdata")));
extern unsigned char DAT_004be304;
extern short DAT_004be2e0;

extern "C" POS_INFO_MAN_WORK * manager_adr_get(void *, int, int, int);

static inline POS_GRP_INFO * grp_info_get(POS_INFO_MAN_WORK *pInfo_man, int id)
{
    POS_GRP_HEAD *pHead;
    POS_GRP_INFO *pGrp;
    int i;

    pHead = pInfo_man->pGrp;
    if (!pHead) return 0;
    pGrp = (POS_GRP_INFO *)(pHead + 1);
    for (i = 0; i < pHead->num; i++, pGrp++) {
        if (pGrp->id == id) return pGrp;
    }
    return 0;
}

void classENEMY_MAN::append_info_entry(EM_APPEND_INFO *pInfo)
{
    POS_INFO_MAN_WORK *pInfo_man;
    SET_POS_INFO *pPos_info;
    int i;
    int no;
    EM_GENERATOR_INFO *pGen;

    mAppend_type = pInfo->type;
    mAppend_file_id = pInfo->file_id[DAT_004be304] & ~0x80;
    mAppend_world_flag = (pInfo->file_id[DAT_004be304] & 0x80) != 0;
    mRoom_limit_num = pInfo->room_limit_num;
    mAppend_scene_no = pInfo->scene_no;
    mpSchedule = pInfo->pSchedule[DAT_004be304];
    mpGenerator_info = pGen = pInfo->pGen_info;
    mGenerator_num = 0;
    if (pGen) {
        for (; pGen->id != -1; pGen++) mGenerator_num++;
    }
    mAppend_set_flag = 0;
    mAppend_set_req_flag = 0;
    for (i = 0; i < 6; i++) mAppend_num[i] = 0;
    if (mAppend_scene_no != -1 && mAppend_scene_no != DAT_004be2e0) return;

    pInfo_man = manager_adr_get(DAT_004b1d70, 23, mAppend_file_id, 0);
    if (pInfo_man) {
        pPos_info = pInfo_man->pInfo;
        for (i = 0; i < pInfo_man->num; i++, pPos_info++) {
            POS_GRP_INFO *pGrp = grp_info_get(pInfo_man, pPos_info->grp_id);
            if (pGrp && !pPos_info->off) {
                EM_APPEND_SCHEDULE_TBL *pSch;
                for (pSch = mpSchedule; pSch->no != -1; pSch++) {
                    if (pSch->no == pPos_info->id) {
                        mAppend_num[pGrp->grp]++;
                        break;
                    }
                }
            }
        }
    }
    for (i = 0; i < 6; i++) {
        mAppend_grp_flag[i] = 0;
        mAppend_rest_num[i] = mAppend_num[i];
    }
    {
        EM_APPEND_SCHEDULE_TBL *pSch = mpSchedule;
        no = 0;
        switch (mAppend_type) {
        case 10:
        case 11:
            while (pSch->no != -1) {
                mAppend_grp_flag[pSch->grp] |= 1 << no;
                no++;
                pSch++;
            }
            break;
        }
    }
}

#endif
