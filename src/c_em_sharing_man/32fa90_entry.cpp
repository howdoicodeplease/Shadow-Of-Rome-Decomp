// Recovered from c_em_sharing_man.cpp: entry at 0x32fa90, 200 bytes.

#ifndef RECOVERED_ENTRY_CPP
#define RECOVERED_ENTRY_CPP

// Sibling clone of reentry (0x32f990) onto entry (0x32fa90) by tools/siblings.py.
// Calls, globals and immediates were mapped from the aligned retail code;
// check the substitutions (README.md) before trusting names.

// Recovered from c_em_sharing_man.cpp: entry at 0x32f990, 248 bytes.
// list append

#ifndef RECOVERED_REENTRY_CPP
#define RECOVERED_REENTRY_CPP

// Recovered from c_em_sharing_man.cpp: classEM_SHARING_MAN::entry at 0x32f990, 248 bytes.

#ifndef RECOVERED_EM_SHARING_REENTRY_CPP
#define RECOVERED_EM_SHARING_REENTRY_CPP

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
    void *malloc(unsigned int size, int align);
};

extern classHEAP DAT_004bd6c0;

extern "C" void *memset(void *, int, unsigned int);

class classEM_SHARING_MAN {
public:
    EM_SHARING_LIST *mpList_tag;
    EM_SHARING_LIST *mpList_last;
    int mList_entry_num;
    EM_SHARING_LIST *mpRoute_search_list;
    EM_SHARING_LIST *entry(classEM_SHARING *pTask);
};

EM_SHARING_LIST *classEM_SHARING_MAN::entry(classEM_SHARING *pTask)
{
    EM_SHARING_LIST *p;
    p = (EM_SHARING_LIST *)DAT_004bd6c0.malloc(12, 16);
    if (p == 0) {
        return 0;
    } else {
        memset(p, 0, 12);
        p->pTask = pTask;
        pTask->mpList = p;
        if (mpList_tag == 0) {
            mpList_tag = p;
        } else {
            mpList_last->pNext = p;
        }
        p->pPrev = mpList_last;
        mpList_last = p;
        mList_entry_num++;
        if (mpRoute_search_list == 0) {
            mpRoute_search_list = p;
        }
    }
    return p;
}

#endif

#endif

#endif
