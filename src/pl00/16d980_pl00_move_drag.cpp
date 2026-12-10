// pl00_move_drag  0x16d980  (264 bytes)  from pl00.cpp
// Drag state: the state-0 inner switch reads the 64-bit attribute of the work
// object at 0x484 (low three bits) and dispatches one motion command; state 0
// then increments m16 and falls through into state 1, which sets mGuard_flag.
// The tail OR constant is 0x00200001 (retail `lui 0x20; ori 1`), not
// 0x20000001, which would encode as `lui 0x2000`.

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
    char pad1[0x20 - 0x17];
    unsigned long mCondition;
    char pad2[0x21c - 0x28];
    classMOTION *m21c;
    char pad3[0x484 - 0x220];
    void *m484;
};

unsigned int pl00_move_drag(classPLAYER *pPl)
{
    *(int *)0x5233a4 = 0;
    switch (pPl->m16) {
    case 0:
        switch ((*(unsigned long *)((char *)*(void **)((char *)pPl + 0x484) + 0x448)) & 7) {
        case 0:
            pPl->m21c->v4(0xa3c, 64);
            break;
        case 1:
        case 3:
            pPl->m21c->v4(0xab7, 64);
            break;
        case 2:
            pPl->m21c->v4(0xa39, 64);
            break;
        }
        pPl->m16 = pPl->m16 + 1;
    case 1:
        *(unsigned char *)((char *)pPl + 0x4c9) = 3;
        break;
    }
    pPl->mCondition |= 0x200001;
    return 0;
}
