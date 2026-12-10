// pl03_move_slide_attack  0x2adcc0  (336 bytes)  from pl03.cpp
// Slide-attack state: state 0 sets condition bit 0x10/0x20 from m17, picks
// motion id 0xe0/0xe1 and calls v4(id | 0xa00, 0x40040), increments m16 and
// falls through into state 1, which waits on the virtual and adjusts the word
// at 0x14 when (condition & 0x0020000000000000) is clear and m514 is set.
// The id must stay a variable ORed with 0xa00 (retail `li v1,0xe0; ori
// a1,v1,0xa00`), and the mask is 0x20 << 48, not 0x20 << 32.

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
    char pad4[0x514 - 0x220];
    void *m514;
};

unsigned int pl03_move_slide_attack(classPLAYER *pPl)
{
    unsigned int ret_flag = 0;
    *(int *)0x5233a4 = 0;
    switch (pPl->m16) {
    case 0:
        {
            unsigned int id;
            if (pPl->m17 == 0) {
                pPl->mCondition |= 0x10;
                id = 0xe0;
            }
            else {
                pPl->mCondition |= 0x20;
                id = 0xe1;
            }
            pPl->m21c->v4(id | 0xa00, 0x40040);
        }
        pPl->m16 = pPl->m16 + 1;
    case 1:
        if (pPl->m21c->v1(0) != 0) {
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
        pPl->mCondition |= 0x40;
    }
    return ret_flag;
}
