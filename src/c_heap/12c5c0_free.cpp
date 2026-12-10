// Recovered from c_heap.cpp: free at 0x12c5c0, 248 bytes.
// heap free: merge into back block, relink free list

#ifndef RECOVERED_FREE_CPP
#define RECOVERED_FREE_CPP

// classHEAP::free at 0x12c5c0, 248 bytes.

#ifndef RECOVERED_HEAP_FREE_CPP
#define RECOVERED_HEAP_FREE_CPP

struct _HI2 {
    _HI2 *pNext;                    // +0x00
    _HI2 *pBack;                    // +0x04
    _HI2 *pNext_s;                  // +0x08
    _HI2 *pBack_s;                  // +0x0c
    unsigned int mSize;             // +0x10
    unsigned int mFree;             // +0x14
    unsigned char _pad_18[8];
};

class classHEAP {
public:
    unsigned char _pad_0[8];
    _HI2 mTop;                      // +0x08
    void free(void * pWork);
};

void classHEAP::free(void * pWork)
{
    _HI2 * pHi;
    _HI2 * pHi_back;
    _HI2 * pHi_back_s;
    _HI2 * pHi_next_s;
    _HI2 * pHi_back_back;
    _HI2 * pTop;

    if (!pWork) {
        return;
    }
    pHi = (_HI2 *)pWork - 1;
    pHi_back = pHi->pBack;
    if (!pHi_back) {
        return;
    }
    pHi_back->mFree += pHi->mSize + pHi->mFree;
    pHi->pBack = 0;
    pTop = pHi->pNext;
    if (pTop == 0) {
        pHi_back->pNext = 0;
    } else {
        pHi_back->pNext = pTop;
        pTop->pBack = pHi_back;
    }
    pHi_back_s = pHi->pBack_s;
    pHi_next_s = pHi->pNext_s;
    if (pHi_back->pBack_s == 0) {
        if (pHi_back_s == 0) {
            pTop = &mTop;
            for (pHi_back_back = pHi_back->pBack; pHi_back_back; pHi_back_back = pHi_back_back->pBack) {
                if (pHi_back_back->pBack_s != 0) {
                    pTop = pHi_back_back;
                    break;
                }
            }
            pHi_next_s = pTop->pNext_s;
            pTop->pNext_s = pHi_back;
            pHi_back->pBack_s = pTop;
            pHi_back->pNext_s = pHi_next_s;
            if (pHi_next_s) {
                pHi_next_s->pBack_s = pHi_back;
            }
        } else {
            pHi_back_s->pNext_s = pHi_back;
            pHi_back->pBack_s = pHi_back_s;
            pHi_back->pNext_s = pHi_next_s;
            if (pHi_next_s) {
                pHi_next_s->pBack_s = pHi_back;
            }
        }
    } else if (pHi_back_s) {
        pHi_back->pNext_s = pHi_next_s;
        if (pHi_next_s) {
            pHi_next_s->pBack_s = pHi_back;
        }
    }
}

#endif

#endif
