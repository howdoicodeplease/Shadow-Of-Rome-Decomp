#ifndef RECOVERED_PL10_CHECK_DRAG_CPP
#define RECOVERED_PL10_CHECK_DRAG_CPP

// Recovered from pl10.cpp: pl10_check_drag at 0x287f70, 160 bytes.
// Same drag-frame accumulation as pl10_check_drag_walk, except the middle arm
// runs when Pl_drag_walk_ck succeeds and adds 0xA00 instead of 0x900.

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

unsigned int pl10_check_drag(classPLAYER *pPl)
{
    unsigned int v;

    if (Pl_drag_ck(pPl) != 0) {
        v = pPl->mRno0;
        *(unsigned int *)((char *)pPl + 0x14) = v + 0x01000b00;
        return 1;
    }
    if (Pl_drag_walk_ck(pPl) != 0) {
        v = pPl->mRno0;
        *(unsigned int *)((char *)pPl + 0x14) = v + 0xA00;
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
