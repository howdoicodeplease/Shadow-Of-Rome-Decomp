// Recovered from c_adj_scr_man.cpp: model_work_free at 0x145d90, 356 bytes.
// small thread clean C

#ifndef RECOVERED_MODEL_WORK_FREE_CPP
#define RECOVERED_MODEL_WORK_FREE_CPP

// classADJ_SCR_MAN::model_work_free  0x145d90  (356 bytes)  from c_adj_scr.cpp
// Frees one model work: its polygon buffer, both grid index tables (base
// grid mBase_div_num^2 entries, extra grid mEx_div_num^2 entries, each entry's
// list first), unlinks it from the manager's model work list, and frees it.

class classHEAP {
public:
    void free(void *p);
};

extern classHEAP DAT_004bd6c0;

struct ADJ_SCR_GRID_INDEX {
    unsigned short *mpList;    // +0x0
    unsigned char _pad_4[0x18 - 0x4];
};

struct ADJ_SCR_MODEL_WORK {
    unsigned char _pad_0[0x8];
    void *mpPoly3;                        // +0x8
    ADJ_SCR_GRID_INDEX *mpIdx[2];         // +0xc
    ADJ_SCR_MODEL_WORK *mpPrev;           // +0x14
    ADJ_SCR_MODEL_WORK *mpNext;           // +0x18
};

class classADJ_SCR_MAN {
public:
    unsigned char _pad_0[0x40];
    short mBase_div_num;                  // +0x40
    short mEx_div_num;                    // +0x42
    unsigned char _pad_44[0x58 - 0x44];
    ADJ_SCR_MODEL_WORK *mpModel_work_tag;  // +0x58
    ADJ_SCR_MODEL_WORK *mpModel_work_last; // +0x5c
    void model_work_free(ADJ_SCR_MODEL_WORK *pWork);
};

void classADJ_SCR_MAN::model_work_free(ADJ_SCR_MODEL_WORK *pWork)
{
    ADJ_SCR_GRID_INDEX *pIdx;
    int i;
    ADJ_SCR_MODEL_WORK *prev;
    ADJ_SCR_MODEL_WORK *next;

    if (pWork == 0)
        return;
    if (pWork->mpPoly3)
        DAT_004bd6c0.free(pWork->mpPoly3);
    if (pWork->mpIdx) {
        if ((pIdx = pWork->mpIdx[0]) != 0) {
            for (i = 0; i < mBase_div_num * mBase_div_num; i++, pIdx++)
                DAT_004bd6c0.free(pIdx->mpList);
            DAT_004bd6c0.free(pWork->mpIdx[0]);
        }
        if ((pIdx = pWork->mpIdx[1]) != 0) {
            for (i = 0; i < mEx_div_num * mEx_div_num; i++, pIdx++)
                DAT_004bd6c0.free(pIdx->mpList);
            DAT_004bd6c0.free(pWork->mpIdx[1]);
        }
    }
    prev = pWork->mpPrev;
    next = pWork->mpNext;
    if (prev) {
        prev->mpNext = next;
        if (next == 0)
            mpModel_work_last = prev;
        else
            next->mpPrev = prev;
    } else {
        mpModel_work_tag = next;
        if (next == 0)
            mpModel_work_last = 0;
        else
            next->mpPrev = prev;
    }
    DAT_004bd6c0.free(pWork);
}

#endif
