// pl10_move_run_shift  0x284720  (272 bytes)  from pl10.cpp
// Run-shift state: state 0 picks motion 0xa2a/0xa2b from m17, increments m16
// and falls through (no break) into state 1, which polls virtual slot 1 and on
// success calls Pl_wait_param_set and reports 1.  The tail OR is 2 when m17 is
// zero and 8 otherwise.

class classMOTION {
public:
    virtual void v0();
    virtual int v1(int);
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

extern "C" void Pl_wait_param_set__FP11classPLAYERi(void *, int);

unsigned int pl10_move_run_shift(classPLAYER *pPl)
{
    unsigned int ret_flag = 0;
    *(int *)0x5233a4 = 1;
    switch (pPl->m16) {
    case 0:
        if (pPl->m17 == 0) {
            pPl->m21c->v4(0xa2a, 0x40040);
        }
        else {
            pPl->m21c->v4(0xa2b, 0x40040);
        }
        pPl->m16 = pPl->m16 + 1;
    case 1:
        if (pPl->m21c->v1(0) != 0) {
            Pl_wait_param_set__FP11classPLAYERi(pPl, 0);
            ret_flag = 1;
        }
        break;
    }
    if (pPl->m17 == 0) {
        pPl->mCondition |= 2;
    }
    else {
        pPl->mCondition |= 8;
    }
    return ret_flag;
}
