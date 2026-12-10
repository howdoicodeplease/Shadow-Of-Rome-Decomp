// move_in  0x2b2360  (160 bytes)  from c_cinesco.cpp
// classCINESCO::move_in.  Mirror of move_out: while the 0x20000 bit of the
// global cine word at 0x4ea16c is set it increments the 64-tick countdown and
// switches to state 2 on overflow; without that bit it switches to state 3 when
// 0x10000 is set, otherwise resets the state and drops 0x10000.
//
// The countdown must be the out-of-line arm (`if ((f & 0x20000) == 0) { ... }`
// first); the natural `!= 0` order puts the countdown on the fall-through and
// the reset block out of line.

class classCINESCO {
public:
    unsigned char m0;
    unsigned char m1;
    short m2;

    void move_in();
};

extern unsigned int DAT_004ea16c;

void classCINESCO::move_in()
{
    unsigned int f = DAT_004ea16c;
    if ((f & 0x20000) == 0) {
        if ((f & 0x10000) != 0) {
            m0 = 3;
            m1 = 0;
            return;
        }
        m2 = 0;
        m0 = 0;
        m1 = 0;
        DAT_004ea16c &= 0xfffeffff;
        return;
    }
    m2 = m2 + 1;
    if (m2 < 64) {
        return;
    }
    m2 = 64;
    m0 = 2;
    m1 = 0;
}
