// pl10_move_drag  0x286ee0  (136 bytes)  from pl10.cpp
// Drag-state leaf: publishes the state id 32 to the global demo flag, runs the
// state-0 motion command 0xa58, then ORs 0x80001 into the 64-bit condition word.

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
    unsigned char m17;
    char pad1[0x20 - 0x18];
    unsigned long mCondition;
    char pad2[0x21c - 0x28];
    classMOTION *m21c;
};

unsigned int pl10_move_drag(classPLAYER *pPl)
{
    *(int *)0x5233a4 = 32;
    switch (pPl->m16) {
    case 0:
        pPl->m21c->v4(0xa58, 64);
        pPl->m16 = pPl->m16 + 1;
        break;
    case 1:
        break;
    }
    pPl->mCondition |= 0x80001;
    return 0;
}
