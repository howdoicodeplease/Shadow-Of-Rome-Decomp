// pl03_move_wait  0x2aea70  (128 bytes)  from pl03.cpp
// Demo-state leaf: bumps the global demo flag, drives one motion command in
// state 0, then sets bit 0 of the 64-bit condition word.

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

int pl03_move_wait(classPLAYER *pPl)
{
    *(int *)0x5233a4 = 1;
    switch (pPl->m16) {
    case 0:
        pPl->m21c->v4(0xa00, 64);
        pPl->m16 = pPl->m16 + 1;
        break;
    case 1:
        break;
    }
    pPl->mCondition = pPl->mCondition | 1;
    return 0;
}
