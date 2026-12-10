// pl03_move_demo_win  0x2ae770  (116 bytes)  from pl03.cpp
// Winning half of the demo-pose pair; identical to pl03_move_demo_lose except
// for the packed direction constant (`(m17 + 247) | 0xa00`).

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
    char pad1[0x21c - 0x18];
    classMOTION *m21c;
};

int pl03_move_demo_win(classPLAYER *p)
{
    switch (p->m16) {
    case 0:
        p->m21c->v4((p->m17 + 247) | 0xa00, 64);
        p->m16 = p->m16 + 1;
        break;
    case 1:
        break;
    }
    return 0;
}
