// em09_pl_ctrl  0x3016f0  (160 bytes)  from em09.cpp
// Player-control mirror of the NPC free block: on state 0 save the global demo
// id into EM09_FREE, publish 2, run motion 0xa00, then (on the next calls) when
// the free flag is set, restore the global, clear the flag *before* the
// aux_control_end call so retail's scheduler puts the `sb` in the jal delay.

class classMOTION {
public:
    virtual void v0();
    virtual void v1();
    virtual void v4(int, int);
};

class classPLAYER {
public:
    char pad0[0x16];
    unsigned char m16;
    char pad1[0x21c - 0x17];
    classMOTION *m21c;
    char pad2[0x584 - 0x220];
    void *m584;
};

class EM09_FREE {
public:
    char pad0[3];
    signed char m3;
    int m4;
};

extern "C" void aux_control_end__14classCHARACTERFi(void *, int);

unsigned int em09_pl_ctrl(classPLAYER *pPl)
{
    EM09_FREE *pFree = (EM09_FREE *)(*(unsigned int *)((char *)pPl + 0x584) + 0x9a0);
    if (pPl->m16 == 0) {
        pFree->m4 = *(int *)0x5233a4;
        *(int *)0x5233a4 = 2;
        pPl->m21c->v4(0xa00, 64);
        pPl->m16 = pPl->m16 + 1;
    }
    if (pFree->m3 != 0) {
        *(int *)0x5233a4 = pFree->m4;
        pFree->m3 = 0;
        aux_control_end__14classCHARACTERFi(pPl, 0);
    }
    return 0;
}
