// Recovered from c_enemy_man.cpp: manage_flag_check at 0x1d3a40, 824 bytes.
// big10 clean C

#ifndef RECOVERED_MANAGE_FLAG_CHECK_CPP
#define RECOVERED_MANAGE_FLAG_CHECK_CPP

// manage_flag_check at 0x1d3a40: find a member of a group whose manage flag matches term.

class classWORK_CORE;

class classEMNPC_CORE {
public:
    unsigned char mAttr;                    // +0x0
    unsigned char _pad_1[0x450 - 1];
    unsigned char mGroup;                   // +0x450
    unsigned char _pad_451[0x734 - 0x451];
    unsigned int mManage_flag;              // +0x734
};

class classEMNPC_UNIT {
public:
    unsigned char mAttr;                    // +0x0
    unsigned char _pad_1[0x84 - 1];
    unsigned char mGroup;                   // +0x84
    unsigned char _pad_85[0xc98 - 0x85];
    unsigned int mManage_flag;              // +0xc98
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST *pNext;
    classEMNPC_CORE *pWork;
};

struct WORLD_UNIT_LIST {
    WORLD_UNIT_LIST *pNext;
    classEMNPC_UNIT *pUnit;
};

extern WORK_MAN_LIST *DAT_004e69e8;
extern WORK_MAN_LIST *DAT_004e69e4;
extern WORLD_UNIT_LIST *DAT_00526aa8;

class classENEMY_MAN {
public:
    int manage_flag_check(classWORK_CORE *pWork, int group, unsigned int flag, int term);
};

static inline int flag_term(unsigned int attr, unsigned int flag, int term)
{
    switch (term) {
    case 0:
        if (attr & flag) return 0x80;
        break;
    case 1:
        if (!(attr & flag)) return 0x80;
        break;
    case 2:
        if (!(attr & flag)) return 0x81;
        break;
    case 3:
        if (attr & flag) return 0x81;
        break;
    }
    return 0;
}

int classENEMY_MAN::manage_flag_check(classWORK_CORE *pWork, int group, unsigned int flag, int term)
{
    WORK_MAN_LIST *pList0;
    classEMNPC_CORE *pEmnpc;
    WORLD_UNIT_LIST *pList1;
    classEMNPC_UNIT *pUnit;
    int ck_flag;

    ck_flag = 0;
    for (pList0 = DAT_004e69e8; pList0; pList0 = pList0->pNext) {
        pEmnpc = pList0->pWork;
        if ((classWORK_CORE *)pEmnpc == pWork) continue;
        if (pEmnpc->mAttr & 8) continue;
        if (pEmnpc->mGroup != group) continue;
        ck_flag = 1;
        { int r = flag_term(pEmnpc->mManage_flag, flag, term);
        if (r) return r & 0x7f; }
    }
    for (pList0 = DAT_004e69e4; pList0; pList0 = pList0->pNext) {
        pEmnpc = pList0->pWork;
        if ((classWORK_CORE *)pEmnpc == pWork) continue;
        if (pEmnpc->mAttr & 8) continue;
        if (pEmnpc->mGroup != group) continue;
        ck_flag = 1;
        { int r = flag_term(pEmnpc->mManage_flag, flag, term);
        if (r) return r & 0x7f; }
    }
    for (pList1 = DAT_00526aa8; pList1; pList1 = pList1->pNext) {
        pUnit = pList1->pUnit;
        if ((classWORK_CORE *)pUnit == pWork) continue;
        if (pUnit->mAttr & 8) continue;
        if (pUnit->mGroup != group) continue;
        ck_flag = 1;
        { int r = flag_term(pUnit->mManage_flag, flag, term);
        if (r) return r & 0x7f; }
    }
    switch (term) {
    case 0:
    case 1:
        return ck_flag;
    case 2:
    case 3:
        return 0;
    }
    return 0;
}

#endif
