// Recovered from c_cockpit.cpp: Get_Npc_situation at 0x200ed0, 404 bytes.
// Fable clean C

#ifndef RECOVERED_GET_NPC_SITUATION_CPP
#define RECOVERED_GET_NPC_SITUATION_CPP

// Get_Npc_situation at 0x200ed0 (c_cockpit.cpp).

class classWORK_MAN;

class classOBJ {
public:
    unsigned char mFlag;           // +0x0
    unsigned char _pad_1;
    unsigned char mId;             // +0x2
    unsigned char _pad_3[0x11 - 3];
    unsigned char mType;           // +0x11
    unsigned char _pad_12[0x30 - 0x12];
    unsigned long mCondition;      // +0x30
    unsigned char _pad_38[0x90 - 0x38];
    float mPos[4];                 // +0x90
};
typedef classOBJ classPLAYER;

struct WORK_MAN_LIST {
    WORK_MAN_LIST * mpNext;        // +0x00
    classOBJ * mpWork;             // +0x04
};

extern WORK_MAN_LIST * DAT_004e69e0[];

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" float Fpu_distance(float *, float *);

static inline classOBJ * search_work(unsigned char group, unsigned char id, unsigned char type)
{
    WORK_MAN_LIST * pList;

    for (pList = DAT_004e69e0[group]; pList; pList = pList->mpNext) {
        if (pList->mpWork->mId == id) {
            if (type != 255) {
                if (pList->mpWork->mType == type) {
                    return pList->mpWork;
                }
            } else {
                return pList->mpWork;
            }
        }
    }
    return 0;
}

signed char Get_Npc_situation(unsigned char group, unsigned char id, unsigned int max_dist, unsigned char type)
{
    classPLAYER * pPl;
    classOBJ * pObj;
    float distance;

    pPl = get_pl_work_adr((classWORK_MAN *)DAT_004e69e0, 0, 0);
    if (!pPl) {
        return 1;
    }
    pObj = search_work(group, id, type);
    if (pObj && pPl) {
        if ((pObj->mFlag & 4) && !(pObj->mFlag & 8)) {
            if (pObj->mCondition & 0x1000000000) {
                return -1;
            }
            distance = Fpu_distance(pPl->mPos, pObj->mPos);
            return (unsigned int)distance < max_dist;
        }
    } else {
        return 1;
    }
    return 0;
}

#endif
