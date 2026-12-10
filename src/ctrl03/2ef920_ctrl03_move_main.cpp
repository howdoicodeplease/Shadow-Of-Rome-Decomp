// ctrl03_move_main  0x2ef920  (172 bytes)  from ctrl03.cpp
// Retail: switch (m4) { 0: nothing; 1: compare the sub-object key with the
// global and free; 2: test one bit of the 0x552230 bit table indexed by the
// sub-object key and free.  The table word must be loaded into a local before
// the test so that MWCC encodes `and v1,v1,a1` (value first) as retail does.

class classCTRL_SUB {
public:
    char pad[0x18];
    int m18;
};

class classCTRL {
public:
    char pad0[4];
    unsigned char m4;
    char pad1[0x3a4 - 5];
    classCTRL_SUB *m3a4;
    void ctrl_free();
};

extern short DAT_004be2e0;
extern unsigned int DAT_00552230[];

void ctrl03_move_main(classCTRL *p)
{
    classCTRL_SUB *q = p->m3a4;
    switch (p->m4) {
    case 0:
        break;
    case 1:
        if (DAT_004be2e0 != q->m18) {
            p->ctrl_free();
        }
        break;
    case 2:
        unsigned int bit = 1u << (q->m18 & 31);
        unsigned int ent = DAT_00552230[(unsigned int)q->m18 >> 5];
        if (ent & bit) {
            p->ctrl_free();
        }
        break;
    }
}
