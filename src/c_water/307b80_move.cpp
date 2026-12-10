#ifndef RECOVERED_C_WATER_MOVE_CPP
#define RECOVERED_C_WATER_MOVE_CPP

// Recovered from c_water.cpp: classWATER::move at 0x307b80, 176 bytes.
// Drains the mpMemory_release list (saving pNext before freeing through
// WATER_MCB::pHeap->free and 0x126f60 on the 0x4a0e60 object), clears the
// list, runs memory_release_check on mpMemory and mpWater_surface, then moves
// each water surface embedded at pMcb+0x10.  pNext must be declared before
// pMcb so the registers match.

class classHEAP {
public:
    void free(void *pWork);
};

struct WATER_MCB {
    unsigned int id;
    WATER_MCB *pNext;
    classHEAP *pHeap;
    unsigned int reserved;
};

class classWATER_SURFACE {
public:
    char pad0[0x2b0];
    void move();
};

class classWATER {
public:
    WATER_MCB *mpMemory;
    WATER_MCB *mpMemory_release;
    WATER_MCB *mpWater_surface;

    void move();
    WATER_MCB *memory_release_check(WATER_MCB *pList);
};

extern char DAT_004a0e60 __attribute__((section(".data")));
extern "C" void ext_126f60(void *, void *);

void classWATER::move()
{
    WATER_MCB *pNext;
    WATER_MCB *pMcb;

    for (pMcb = mpMemory_release; pMcb != 0; pMcb = pNext) {
        pNext = pMcb->pNext;
        pMcb->pHeap->free(pMcb);
        ext_126f60(&DAT_004a0e60, pMcb);
    }
    mpMemory_release = 0;
    mpMemory = memory_release_check(mpMemory);
    mpWater_surface = memory_release_check(mpWater_surface);
    for (pMcb = mpWater_surface; pMcb != 0; pMcb = pMcb->pNext)
        ((classWATER_SURFACE *)((char *)pMcb + 0x10))->move();
}

#endif
