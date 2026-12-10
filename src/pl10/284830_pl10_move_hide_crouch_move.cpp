// pl10_move_hide_crouch_move  0x284830  (328 bytes)  from pl10.cpp
// Crouching-hide move state: state 0 picks motion 0xaf0/0x40040 or
// 0xfff0af0/0x400c0 from m17 and falls through into state 1, which polls the
// virtual and bumps the word at 0x14 by 0x1100/0xc00, reporting 1.  The tail
// publishes 0xe0/0xa0 and ORs 0x1181/0x181 by bit 0x100000 of m7ec.

class classMOTION {
public:
    virtual void v0();
    virtual int v1(int);
    virtual void v4(int, int);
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
    classMOTION *m21c;
    char pad4[0x7ec - 0x220];
    unsigned int m7ec;
};

unsigned int pl10_move_hide_crouch_move(classPLAYER *pPl)
{
    unsigned int ret_flag = 0;
    switch (pPl->m16) {
    case 0:
        if (pPl->m17 == 0) {
            pPl->m21c->v4(0xaf0, 0x40040);
        }
        else {
            pPl->m21c->v4((0xfff << 16) | 0xaf0, 0x400c0);
        }
        pPl->m16 = pPl->m16 + 1;
    case 1:
        if (pPl->m21c->v1(0) != 0) {
            if (pPl->m17 == 0) {
                *(unsigned int *)&pPl->mRno0 = pPl->mRno0 + 0x1100;
            }
            else {
                *(unsigned int *)&pPl->mRno0 = pPl->mRno0 + 0xc00;
            }
            ret_flag = 1;
        }
        break;
    }
    if ((pPl->m7ec & 0x100000) != 0) {
        *(int *)0x5233a4 = 0xe0;
        pPl->mCondition |= 0x1181;
    }
    else {
        *(int *)0x5233a4 = 0xa0;
        pPl->mCondition |= 0x181;
    }
    return ret_flag;
}
