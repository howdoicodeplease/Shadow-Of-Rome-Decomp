// pl03_move_speed_up  0x2ae900  (368 bytes)  from pl03.cpp
// Three-state demo leaf.  State 0 dispatches a motion command (falling through
// into state 1), state 1 waits until the spline frame reaches 21, state 2 polls
// a virtual and adjusts the word at 0x14.  Two details decide the bytes: the
// 64-bit condition test uses 0x0020000000000000 (retail `lui 0x20; dsll32`, the
// `N << 48` trap), and the frame test must be written `<= 20` so MWCC emits
// `sltiu at,v0,21`; `< 21` puts the result in v0 instead (two words off).

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int);
    virtual void v4(int, int);
    unsigned int frame_no_get(unsigned int);
};

class classPLAYER {
public:
    char pad0[0x14];
    unsigned char mRno0;
    char pad1[0x16 - 0x15];
    unsigned char m16;
    unsigned char m17;
    char pad2[0x20 - 0x18];
    unsigned long mCondition;
    char pad3[0x21c - 0x28];
    classMOTION_SPLINE *m21c;
    char pad4[0x514 - 0x220];
    void *m514;
};

unsigned int pl03_move_speed_up(classPLAYER *pPl)
{
    unsigned int ret_flag = 0;
    switch (pPl->m16) {
    case 0:
        pPl->m21c->v4(0xa09, 0x40040);
        pPl->m16 = pPl->m16 + 1;
    case 1:
        if (pPl->m21c->frame_no_get(0) <= 20) {
            break;
        }
        pPl->mCondition |= 4;
        pPl->m16 = pPl->m16 + 1;
        break;
    case 2:
        if (pPl->m21c->v1(0) == 0) {
            break;
        }
        {
            unsigned int v;
            if ((pPl->mCondition & 0x0020000000000000UL) != 0) {
                v = 0;
            }
            else if (pPl->m514 != 0) {
                v = 1;
            }
            else {
                v = 0;
            }
            if (v != 0) {
                *(unsigned int *)&pPl->mRno0 = pPl->mRno0 + 6400;
            }
            else {
                *(unsigned int *)&pPl->mRno0 = pPl->mRno0;
            }
            ret_flag = 1;
        }
        break;
    }
    if (pPl->m514 != 0) {
        pPl->mCondition |= 0x42;
    }
    else {
        pPl->mCondition |= 3;
    }
    return ret_flag;
}
