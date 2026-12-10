// Recovered from c_water.cpp: create_water at 0x307cd0, 184 bytes.
// small thread clean C

#ifndef RECOVERED_CREATE_WATER_CPP
#define RECOVERED_CREATE_WATER_CPP

// classWATER::create_water  0x307cd0  (184 bytes)  from c_water.cpp
// Allocates a "WMCB"-tagged block, links it into the water list, clears and
// initialises the surface behind the 16-byte header and logs it.

class classHEAP;
class classWATER_SURFACE;

struct WATER_MCB {
    char id[4];
    WATER_MCB *next;
    classHEAP *pHeap;
    int pad;
};

class classWATER {
public:
    unsigned char _pad_0[8];
    WATER_MCB *pTop; // +0x8
    classWATER_SURFACE *create_water(void);
};

extern char DAT_004bd6c0[];
extern char DAT_004a0ec0[];

extern "C" unsigned int *malloc(classHEAP *, unsigned int, int);
extern "C" void FUN_00125d58(void *, int, unsigned int);
extern "C" unsigned int init(classWATER_SURFACE *);
extern "C" void FUN_00126f60(char *, ...);

classWATER_SURFACE *classWATER::create_water(void)
{
    WATER_MCB *p;
    classWATER_SURFACE *pWater;
    classHEAP *pHeap = (classHEAP *)DAT_004bd6c0;

    p = (WATER_MCB *)malloc(pHeap, 704, 16);
    if (!p)
        return 0;
    p->id[0] = 'W';
    p->id[1] = 'M';
    p->id[2] = 'C';
    p->id[3] = 'B';
    pWater = (classWATER_SURFACE *)(p + 1);
    p->next = pTop;
    p->pHeap = pHeap;
    pTop = p;
    FUN_00125d58(pWater, 0, 688);
    init(pWater);
    FUN_00126f60(DAT_004a0ec0, pWater);
    return pWater;
}

#endif
