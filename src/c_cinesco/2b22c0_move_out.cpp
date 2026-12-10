// move_out  0x2b22c0  (152 bytes)  from c_cinesco.cpp
// classCINESCO::move_out.  Leaves the letterbox when the 0x20000 bit of the
// global cine flag at 0x4ea16c is set: bit 0x10000 selects the immediate exit
// (state 1), otherwise a 64-tick countdown (state 2) runs.  Without the request
// the countdown at +2 is decremented; at zero the state and flags are cleared
// and bit 0x10000 of the global word is dropped.
//
// The global is read twice; keeping both reads as member-independent globals
// reproduces retail's separate `lui at,0x4f` sequences.  The final mask is
// 0xfffeffff (`lui 0xfffe` + `ori 0xffff`).

class classCINESCO {
public:
    unsigned char m0;
    unsigned char m1;
    short m2;

    void move_out();
};

extern unsigned int DAT_004ea16c;

void classCINESCO::move_out()
{
    if ((DAT_004ea16c & 0x20000) != 0) {
        if ((DAT_004ea16c & 0x10000) != 0) {
            m0 = 1;
            m1 = 0;
            return;
        }
        m2 = 64;
        m0 = 2;
        m1 = 0;
        return;
    }
    m2 = m2 - 1;
    if (m2 > 0) {
        return;
    }
    m2 = 0;
    m0 = 0;
    m1 = 0;
    DAT_004ea16c &= 0xfffeffff;
}
