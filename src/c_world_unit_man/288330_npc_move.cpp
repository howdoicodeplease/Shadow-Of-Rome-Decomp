// Recovered from c_world_unit_man.cpp: npc_move at 0x288330, 440 bytes.
// classWORLD_UNIT_MAN::npc_move: nested inlines list_cut/unq_free/unit_delete + inline_depth(8)

#ifndef RECOVERED_NPC_MOVE_CPP
#define RECOVERED_NPC_MOVE_CPP

#pragma inline_depth(8)
class classEM_SHARING;

class classEM_SHARING_MAN {
public:
    void remove(classEM_SHARING *);
};

class classHEAP {
public:
    void free(void *);
};

class classWORLD_UNIT {
public:
    unsigned char mFlag;
    unsigned char mType;
    char pad2[0xc - 2];
    int mUnq_id;
};

class classEMNPC_UNIT : public classWORLD_UNIT {
public:
    void unit_main();
};

class WORLD_UNIT_LIST {
public:
    WORLD_UNIT_LIST *pNext;
    classWORLD_UNIT *pUnit;
    unsigned int unq_id;
    unsigned int reserved;
};

class WORLD_UNIT_MAN_LIST_FLG {
public:
    unsigned int mList_busy_flag[8];
    unsigned int mList_busy_old_flag[8];
};

class classWORLD_UNIT_MAN {
public:
    WORLD_UNIT_LIST *(mpList_tag[16]);
    WORLD_UNIT_LIST *(mpList_last[16]);
    WORLD_UNIT_MAN_LIST_FLG mList_flag[16];
    void npc_move();
    inline WORLD_UNIT_LIST *list_cut(classWORLD_UNIT *pUnit);
    inline void unq_free(int type, int *pId);
    inline void unit_delete(classWORLD_UNIT *pUnit);
};

extern classEM_SHARING_MAN DAT_00558540;
extern classHEAP DAT_004bd6f0;

inline WORLD_UNIT_LIST *classWORLD_UNIT_MAN::list_cut(classWORLD_UNIT *pUnit)
{
    WORLD_UNIT_LIST **ppTag = &mpList_tag[pUnit->mType - 0x40];
    WORLD_UNIT_LIST **ppLast = &mpList_last[pUnit->mType - 0x40];
    WORLD_UNIT_LIST *pList;
    WORLD_UNIT_LIST *pPrev = 0;
    for (pList = *ppTag; pList; pList = pList->pNext) {
        if (pList->pUnit == pUnit) {
            if (pPrev == 0)
                *ppTag = pList->pNext;
            else
                pPrev->pNext = pList->pNext;
            if (pList == *ppLast)
                *ppLast = pPrev;
            return pList;
        }
        pPrev = pList;
    }
    return 0;
}

inline void classWORLD_UNIT_MAN::unq_free(int type, int *pId)
{
    if (*pId >= 0) {
        mList_flag[type - 0x40].mList_busy_flag[(*pId & 0xffff) >> 5] &= ~(1 << (*pId & 0x1f));
        *pId = -1;
    }
}

inline void classWORLD_UNIT_MAN::unit_delete(classWORLD_UNIT *pUnit)
{
    WORLD_UNIT_LIST *pList = list_cut(pUnit);
    if (pList) {
        switch (pUnit->mType) {
        case 0x40:
            break;
        case 0x42:
        case 0x41:
            DAT_00558540.remove((classEM_SHARING *)((char *)pUnit + 0xd00));
            break;
        case 0x44:
        case 0x48:
            break;
        }
        unq_free(pUnit->mType, &pUnit->mUnq_id);
        DAT_004bd6f0.free(pList);
    }
}

void classWORLD_UNIT_MAN::npc_move()
{
    WORLD_UNIT_LIST *pList;
    classEMNPC_UNIT *pEm;

    for (pList = mpList_tag[1]; pList; pList = pList->pNext) {
        pEm = (classEMNPC_UNIT *)pList->pUnit;
        if (!(pEm->mFlag & 8))
            pEm->unit_main();
        else
            unit_delete(pEm);
    }
}

#endif
