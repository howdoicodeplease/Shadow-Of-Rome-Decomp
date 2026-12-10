class WORK_MAN_CORE {
public:
    unsigned char pad0[2];
    unsigned char mId;
    unsigned char mType;
};

class WORK_MAN_LIST {
public:
    WORK_MAN_LIST* mpNext;
    WORK_MAN_CORE* mpWork;
};

class classWORK_MAN {
public:
    WORK_MAN_LIST* mList[64];
    WORK_MAN_LIST* list_search(unsigned char group, unsigned char id, unsigned char type, WORK_MAN_LIST* pWml);
};

WORK_MAN_LIST* classWORK_MAN::list_search(unsigned char group, unsigned char id, unsigned char type, WORK_MAN_LIST* pWml)
{
    WORK_MAN_LIST* pList = pWml;

    if (pList == 0) {
        pList = mList[group];
    } else {
        pList = pWml;
    }
    if (pList != 0) {
        do {
            if (pList->mpWork->mId == id && pList->mpWork->mType == type) {
                return pList;
            }
            pList = pList->mpNext;
        } while (pList != 0);
    }
    return 0;
}
