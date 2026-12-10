// Recovered from c_heap.cpp: malloc at 0x12c6c0, 272 bytes.
// Fable clean C

#ifndef RECOVERED_MALLOC_CPP
#define RECOVERED_MALLOC_CPP

// classHEAP::malloc at 0x12c6c0, 272 bytes.

#ifndef RECOVERED_HEAP_MALLOC_CPP
#define RECOVERED_HEAP_MALLOC_CPP

struct _HI2 {
    _HI2 *pNext;                    // +0x00
    _HI2 *pBack;                    // +0x04
    _HI2 *pNext_s;                  // +0x08
    _HI2 *pBack_s;                  // +0x0c
    unsigned int mSize;             // +0x10
    unsigned int mFree;             // +0x14
    unsigned int mAlign_size;       // +0x18
    unsigned char _pad_1c[4];
};

class classHEAP {
public:
    unsigned char _pad_0[8];
    _HI2 mTop;                      // +0x08
    unsigned int * malloc(unsigned int size, int align_mask);
};

unsigned int * classHEAP::malloc(unsigned int size, int align_mask)
{
    _HI2 *pHi;
    _HI2 *pHi_next;
    _HI2 *pHi_next_next;
    _HI2 *pHi_back;
    unsigned int use_block;
    unsigned int align_size;
    unsigned int use_size;

    if (!size) {
        return 0;
    }
    use_block = (size + (align_mask + 32) + 15) >> 4;
    pHi = mTop.pNext_s;
    pHi_back = &mTop;
    while (pHi) {
        use_size = pHi->mSize;
        if (pHi->mFree >= use_block) {
        align_size = pHi->mAlign_size;
        align_mask = -align_mask;
        pHi_next = (_HI2 *)((((unsigned int)pHi + (use_size << 4) + 32 - align_size) + ~align_mask) & align_mask) - 1;
        pHi_next_next = pHi->pNext;
        pHi_next->pNext = pHi_next_next;
        align_size += (unsigned int)pHi_next - (unsigned int)pHi - (use_size << 4);
        if (pHi_next_next) {
            pHi_next_next->pBack = pHi_next;
        }
        pHi_next->pBack = pHi;
        pHi_next->mSize = use_block;
        pHi_next->mAlign_size = align_size;
        pHi_next->mFree = pHi->mFree - use_block;
        pHi->pNext = pHi_next;
        pHi->mFree = 0;
        pHi->pBack_s = 0;
        use_size = (unsigned int)pHi->pNext_s;
        if (pHi_next->mFree) {
            pHi_next->pBack_s = pHi_back;
            pHi_back->pNext_s = pHi_next;
            pHi_next->pNext_s = (_HI2 *)use_size;
            if ((_HI2 *)use_size) {
                ((_HI2 *)use_size)->pBack_s = pHi_next;
            }
        } else {
            pHi_next->pNext_s = 0;
            pHi_next->pBack_s = 0;
            pHi_back->pNext_s = (_HI2 *)use_size;
            if ((_HI2 *)use_size) {
                ((_HI2 *)use_size)->pBack_s = pHi_back;
            }
        }
        return (unsigned int *)(pHi_next + 1);
        }
        pHi_back = pHi;
        pHi = pHi->pNext_s;
    }
    return 0;
}

#endif

#endif
