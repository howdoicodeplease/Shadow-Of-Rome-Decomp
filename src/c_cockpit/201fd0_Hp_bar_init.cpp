// Recovered from c_cockpit.cpp: Hp_bar_init at 0x201fd0, 1636 bytes.
// Hp_bar_init

// Hp_bar_init at 0x201fd0 (c_cockpit.cpp)

#ifndef RECOVERED_HP_BAR_INIT_CPP
#define RECOVERED_HP_BAR_INIT_CPP

struct GAUGE_PARAM {
    int _pad[2];
};

class classGAUGE {
public:
    unsigned char _pad_0[0x7a];
    unsigned char mKind;            // +0x7a
    unsigned char _pad_7b[0x88 - 0x7b];
    void init(GAUGE_PARAM *, int, int);
};

class classEMNPC_CORE {
public:
    unsigned char mFlag;            // +0x00
    unsigned char _pad_1;
    unsigned char mId;              // +0x02
    unsigned char _pad_3[0x11 - 3];
    unsigned char mSub_id;          // +0x11
    unsigned char _pad_12[0x380 - 0x12];
    short mHp;                      // +0x380
    short mHp_max;                  // +0x382
};
typedef classEMNPC_CORE classPLAYER;

struct WORK_MAN_LIST {
    WORK_MAN_LIST * next;
    classEMNPC_CORE * pWork;
};

class classWORK_MAN {
public:
    unsigned char _pad_0[4];
    WORK_MAN_LIST * mpEm_list;      // +0x04
    WORK_MAN_LIST * mpNpc_list;     // +0x08
};

struct CKP_WORK {
    unsigned char _pad_0[0x2bc];
    classGAUGE mGauge[4];           // +0x2bc
    unsigned char _pad_4dc[0x43d5 - 0x4dc];
    unsigned char mHp_req[3];       // +0x43d5
};

extern classWORK_MAN DAT_004e69e0;
extern CKP_WORK DAT_004ff610;
extern GAUGE_PARAM DAT_004411d0[];

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);

static inline classEMNPC_CORE * npc_search(WORK_MAN_LIST * pList, unsigned char id)
{
    for (; pList; pList = pList->next) {
        if (pList->pWork->mId == id) {
            return pList->pWork;
        }
    }
    return 0;
}

static inline classEMNPC_CORE * npc_search_sub(WORK_MAN_LIST * pList, unsigned char id, unsigned char sub)
{
    for (; pList; pList = pList->next) {
        if (pList->pWork->mId == id && pList->pWork->mSub_id == sub) {
            return pList->pWork;
        }
    }
    return 0;
}

void Hp_bar_init(unsigned char no)
{
    classPLAYER * pPl;
    classEMNPC_CORE * pNpc;
    unsigned char i;
    unsigned char tbl_no;

    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    if (!pPl) {
        return;
    }
    switch (no) {
    case 0:
        DAT_004ff610.mGauge[0].init(&DAT_004411d0[0], pPl->mHp_max, pPl->mHp);
        break;
    case 1:
        for (i = 0; i < 3; i++) {
            if (!DAT_004ff610.mHp_req[i]) {
                continue;
            }
            pNpc = 0;
            switch (DAT_004ff610.mHp_req[i]) {
            case 1:
                pNpc = npc_search(DAT_004e69e0.mpNpc_list, 245);
                tbl_no = 1;
                break;
            case 2:
                pNpc = npc_search(DAT_004e69e0.mpEm_list, 17);
                tbl_no = 1;
                break;
            case 3:
                pNpc = npc_search_sub(DAT_004e69e0.mpEm_list, 18, 0);
                tbl_no = 1;
                break;
            case 4:
                pNpc = npc_search_sub(DAT_004e69e0.mpEm_list, 18, 1);
                tbl_no = 1;
                break;
            case 5:
                pNpc = npc_search_sub(DAT_004e69e0.mpEm_list, 18, 2);
                tbl_no = 1;
                break;
            case 7:
                pNpc = npc_search(DAT_004e69e0.mpNpc_list, 32);
                tbl_no = 2;
                break;
            case 8:
                pNpc = npc_search(DAT_004e69e0.mpNpc_list, 35);
                tbl_no = 2;
                break;
            case 18:
                pNpc = npc_search(DAT_004e69e0.mpNpc_list, 250);
                tbl_no = 2;
                break;
            case 9:
                pNpc = npc_search(DAT_004e69e0.mpNpc_list, 34);
                tbl_no = 2;
                break;
            case 10:
                pNpc = npc_search(DAT_004e69e0.mpNpc_list, 242);
                tbl_no = 2;
                break;
            case 11:
                pNpc = npc_search(DAT_004e69e0.mpNpc_list, 49);
                tbl_no = 2;
                break;
            case 12:
                pNpc = npc_search(DAT_004e69e0.mpNpc_list, 50);
                tbl_no = 2;
                break;
            case 13:
                pNpc = npc_search(DAT_004e69e0.mpNpc_list, 46);
                tbl_no = 2;
                break;
            case 14:
                pNpc = npc_search(DAT_004e69e0.mpNpc_list, 47);
                tbl_no = 2;
                break;
            case 15:
                pNpc = npc_search(DAT_004e69e0.mpNpc_list, 48);
                tbl_no = 2;
                break;
            case 16:
                pNpc = npc_search(DAT_004e69e0.mpNpc_list, 53);
                tbl_no = 2;
                break;
            case 17:
                pNpc = npc_search(DAT_004e69e0.mpNpc_list, 66);
                tbl_no = 2;
                break;
            }
            if (pNpc && pNpc->mHp != 0) {
                DAT_004ff610.mGauge[i + 1].init(&DAT_004411d0[tbl_no], pNpc->mHp_max, pNpc->mHp);
                DAT_004ff610.mGauge[i + 1].mKind = DAT_004ff610.mHp_req[i];
                DAT_004ff610.mHp_req[i] = 0;
            }
        }
        break;
    }
}

#endif
