// emf3_damage_panic  0x3bbfe0  (228 B)  from emf3.cpp
// Two-state damage-panic reaction.  The signed byte at +0x668 selects the
// case.  Case 0 sets bit 0 of the 64-bit word at +0x30, calls motion f2(2726,
// 64), seeds +0x270 = 4, increments +0x668 and calls
// Call_dmg_se(pCom, 0x0b00090d, 0).  Case 1 calls motion f1(0); on success it
// calls frame_add_set(0, 0) and returns 1.  All paths then OR 0x40 into the
// +0x30 word and return the accumulated flag.
//
// The dispatch must be a switch on the +0x668 byte: the goto form lets MWCC
// put case 0 inline and shrinks the function to 212 B.  The `pCom->m668++`
// must appear before Call_dmg_se in source; MWCC then computes it early and
// places the byte store in the jal delay slot (0x3bc060).  The vtable header
// is 8 bytes, so +12/+16 are virtual methods f1(int)/f2(int,int).  Verified
// byte-exact.

class classMOTION_SPLINE {
public:
    virtual void f0();
    virtual int f1(int);
    virtual void f2(int, int);
    void frame_add_set(int, unsigned int);
};

class classCHARACTER {
public:
    char pad30[0x30];
    unsigned long m30;
    char pad21c[0x21c - 0x38];
    classMOTION_SPLINE *m21c;
    char pad270[0x270 - 0x220];
    short m270;
    char pad668[0x668 - 0x272];
    signed char m668;
};

extern "C" void Call_dmg_se(classCHARACTER *, unsigned int, unsigned char);

int emf3_damage_panic(classCHARACTER *pCom)
{
    unsigned int ret_flag = 0;
    switch (pCom->m668) {
    case 0:
        pCom->m30 |= 1;
        pCom->m21c->f2(2726, 64);
        pCom->m270 = 4;
        pCom->m668++;
        Call_dmg_se(pCom, 0x0b00090d, 0);
        break;
    case 1:
        if (pCom->m21c->f1(0)) {
            pCom->m21c->frame_add_set(0, 0);
            ret_flag = 1;
        }
        break;
    }
    pCom->m30 |= 0x40;
    return ret_flag;
}
