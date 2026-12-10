// Recovered from c_em_sharing_man.cpp: remove at 0x32f8d0, 188 bytes.
// list unlink

#ifndef RECOVERED_REMOVE_CPP
#define RECOVERED_REMOVE_CPP

// Recovered from c_em_sharing_man.cpp: classEM_SHARING_MAN::remove at 0x32f8d0, 188 bytes.

#ifndef RECOVERED_EM_SHARING_REMOVE_CPP
#define RECOVERED_EM_SHARING_REMOVE_CPP

class classEM_SHARING;

struct EM_SHARING_LIST {
    classEM_SHARING *pTask;
    EM_SHARING_LIST *pPrev;
    EM_SHARING_LIST *pNext;
};

class classEM_SHARING {
public:
    char pad0[0x98];
    EM_SHARING_LIST *mpList;
};

class classHEAP {
public:
    void free(void *p);
};

extern classHEAP DAT_004bd6c0;

class classEM_SHARING_MAN {
public:
    EM_SHARING_LIST *mpList_tag;
    EM_SHARING_LIST *mpList_last;
    int mList_entry_num;
    EM_SHARING_LIST *mpRoute_search_list;
    void remove(classEM_SHARING *pTask);
};

void classEM_SHARING_MAN::remove(classEM_SHARING *pTask)
{
    EM_SHARING_LIST *p = pTask->mpList;
    if (p != 0) {
        if (mpRoute_search_list == p) {
            mpRoute_search_list = p->pNext;
        }
        if (p->pPrev == 0) {
            mpList_tag = p->pNext;
        } else {
            p->pPrev->pNext = p->pNext;
        }
        if (p->pNext == 0) {
            mpList_last = p->pPrev;
        } else {
            p->pNext->pPrev = p->pPrev;
        }
        mList_entry_num--;
        DAT_004bd6c0.free(p);
        pTask->mpList = 0;
        if (mpRoute_search_list == 0) {
            mpRoute_search_list = mpList_tag;
        }
    }
}

#endif

#endif
