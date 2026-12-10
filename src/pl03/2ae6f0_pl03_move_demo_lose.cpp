// pl03_move_demo_lose  0x2ae6f0  (116 bytes)  from pl03.cpp
// The losing half of the demo-pose pair: state 0 dispatches one motion command
// with the packed direction `(m17 + 249) | 0xa00` and advances the state.  The
// sibling pl03_move_demo_start (0x2ae7f0) differs only in the constant 240 and
// has no `| 0xa00`.  The join-point nop appears without an explicit pad.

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

int pl03_move_demo_lose(classPLAYER *p)
{
    switch (p->m16) {
    case 0:
        p->m21c->v4((p->m17 + 249) | 0xa00, 64);
        p->m16 = p->m16 + 1;
        break;
    case 1:
        break;
    }
    return 0;
}
