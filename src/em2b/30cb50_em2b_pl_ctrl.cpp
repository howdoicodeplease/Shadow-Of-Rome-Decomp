// em2b_pl_ctrl  0x30cb50  (160 bytes)  from em2b.cpp
// Same player-control body as em09_pl_ctrl; EM2B_FREE holds the saved global at
// +0 and the free flag at +4.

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

class EM2B_FREE {
public:
    int m0;
    signed char m4;
};

extern "C" void aux_control_end__14classCHARACTERFi(void *, int);

unsigned int em2b_pl_ctrl(classPLAYER *pPl)
{
    EM2B_FREE *pFree = (EM2B_FREE *)(*(unsigned int *)((char *)pPl + 0x584) + 0x9a0);
    if (pPl->m16 == 0) {
        pFree->m0 = *(int *)0x5233a4;
        *(int *)0x5233a4 = 2;
        pPl->m21c->v4(0xa00, 64);
        pPl->m16 = pPl->m16 + 1;
    }
    if (pFree->m4 != 0) {
        *(int *)0x5233a4 = pFree->m0;
        pFree->m4 = 0;
        aux_control_end__14classCHARACTERFi(pPl, 0);
    }
    return 0;
}
