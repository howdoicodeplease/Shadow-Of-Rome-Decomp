// npc01_pl_ctrl  0x277c10  (160 bytes)  from npc01.cpp
// Same player-control body; NPC01_FREE holds the saved global at +8 and the
// free flag at +6.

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

class NPC01_FREE {
public:
    char pad0[6];
    signed char m6;
    int m8;
};

extern "C" void aux_control_end__14classCHARACTERFi(void *, int);

unsigned int npc01_pl_ctrl(classPLAYER *pPl)
{
    NPC01_FREE *pFree = (NPC01_FREE *)(*(unsigned int *)((char *)pPl + 0x584) + 0x9a0);
    if (pPl->m16 == 0) {
        pFree->m8 = *(int *)0x5233a4;
        *(int *)0x5233a4 = 2;
        pPl->m21c->v4(0xa00, 64);
        pPl->m16 = pPl->m16 + 1;
    }
    if (pFree->m6 != 0) {
        *(int *)0x5233a4 = pFree->m8;
        pFree->m6 = 0;
        aux_control_end__14classCHARACTERFi(pPl, 0);
    }
    return 0;
}
