#ifndef RECOVERED_PL10_CHECK_DRAG_WALK_CPP
#define RECOVERED_PL10_CHECK_DRAG_WALK_CPP

// Recovered from pl10.cpp: pl10_check_drag_walk at 0x287ed0, 160 bytes.
// Adds a drag-frame delta to the packed word at +0x14 when Pl_drag_ck hits, or
// when Pl_drag_walk_ck misses, or when mpHold is null; returns 1 for those
// cases and 0 otherwise.  The read is the byte mRno0 (lbu) but the write is a
// 32-bit store, so the source must use the int store through the address.

class classWORK_CORE;

class classPLAYER {
public:
    char pad0[0x14];
    unsigned char mRno0;
    char pad1[0x484 - 0x15];
    classWORK_CORE *mpHold;

    unsigned int check();
};

unsigned int Pl_drag_ck(classPLAYER *pPl);
unsigned int Pl_drag_walk_ck(classPLAYER *pPl);

unsigned int pl10_check_drag_walk(classPLAYER *pPl)
{
    unsigned int v;

    if (Pl_drag_ck(pPl) != 0) {
        v = pPl->mRno0;
        *(unsigned int *)((char *)pPl + 0x14) = v + 0x01000b00;
        return 1;
    }
    if (Pl_drag_walk_ck(pPl) == 0) {
        v = pPl->mRno0;
        *(unsigned int *)((char *)pPl + 0x14) = v + 0x900;
        return 1;
    }
    if (pPl->mpHold == 0) {
        v = pPl->mRno0;
        *(unsigned int *)((char *)pPl + 0x14) = v + 0x02000b00;
        return 1;
    }
    return 0;
}

#endif
