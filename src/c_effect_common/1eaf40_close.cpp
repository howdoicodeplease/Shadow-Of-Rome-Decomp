// Recovered from c_effect_common.cpp: close at 0x1eaf40, 224 bytes.
// small thread clean C

#ifndef RECOVERED_CLOSE_CPP
#define RECOVERED_CLOSE_CPP

// classEFC_SYS_COMMON::close  0x1eaf40  (224 bytes)  from c_effect_common.cpp
// Frees the work's buffer, unlinks it from the active list and appends it to
// the free list; returns the next active work.

class classHEAP;

class classEFC_WORK {
public:
    unsigned char _pad_0[8];
    classEFC_WORK *mpPrev; // +0x8
    classEFC_WORK *mpNext; // +0xc
    unsigned char _pad_10[32];
    unsigned int m30; // +0x30
    unsigned char _pad_34[4];
    void *mpBuff; // +0x38
};

class classEFC_SYS_COMMON {
public:
    unsigned char _pad_0[96];
    classEFC_WORK *mpTop; // +0x60
    classEFC_WORK *mpEnd; // +0x64
    classEFC_WORK *mpFree_top; // +0x68
    classEFC_WORK *mpFree_end; // +0x6c
    classEFC_WORK *close(classEFC_WORK *pEw);
};

extern unsigned char DAT_004bd6c0[];

extern "C" void free(classHEAP *, void *);

classEFC_WORK *classEFC_SYS_COMMON::close(classEFC_WORK *pEw)
{
    classEFC_WORK *pNext;

    if (pEw->mpBuff) {
        free((classHEAP *)DAT_004bd6c0, pEw->mpBuff);
        pEw->mpBuff = 0;
    }
    if (!pEw->mpPrev) {
        if (!(mpTop = pEw->mpNext))
            mpEnd = 0;
        else
            pEw->mpNext->mpPrev = 0;
    } else {
        if (!(pEw->mpPrev->mpNext = pEw->mpNext))
            mpEnd = pEw->mpPrev;
        else
            pEw->mpNext->mpPrev = pEw->mpPrev;
    }
    if (!mpFree_top) {
        pEw->mpPrev = 0;
        mpFree_top = mpFree_end = pEw;
    } else {
        pEw->mpPrev = mpFree_end;
        mpFree_end->mpNext = pEw;
        mpFree_end = pEw;
    }
    pNext = pEw->mpNext;
    pEw->mpNext = 0;
    pEw->m30 = 0;
    return pNext;
}

#endif
