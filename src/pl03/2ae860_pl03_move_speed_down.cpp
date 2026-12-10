// pl03_move_speed_down  0x2ae860  (156 bytes)  from pl03.cpp
// Demo-state leaf: one motion command in state 0, then a 64-bit condition-word
// OR whose constants depend on mpTarget.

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
    char pad3[0x514 - 0x220];
    void *m514;
};

int pl03_move_speed_down(classPLAYER *pPl)
{
    switch (pPl->m16) {
    case 0:
        pPl->m21c->v4(0xa02, 80);
        pPl->m16 = pPl->m16 + 1;
        break;
    case 1:
        break;
    }
    if (pPl->m514 != 0) {
        pPl->mCondition |= 0x48;
    }
    else {
        pPl->mCondition |= 9;
    }
    return 0;
}
