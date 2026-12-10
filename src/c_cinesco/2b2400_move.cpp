// Recovered from c_cinesco.cpp: move at 0x2b2400, 336 bytes.
// exact

#ifndef RECOVERED_MOVE_CPP
#define RECOVERED_MOVE_CPP

// classCINESCO::move (0x2b2400): the cinema-scope bar state machine.

class classCINESCO {
public:
    unsigned char m0;
    unsigned char m1;
    short m2;
    unsigned int m4;

    void move();
    void move_in();
    void move_out();
    void trans(unsigned int);
};

extern unsigned int DAT_004ea16c;
extern unsigned int DAT_004ea170;

void classCINESCO::move()
{
    if (!(DAT_004ea170 & 0x800000)) {
        switch (m0) {
        case 0: {
            unsigned int f = DAT_004ea16c;
            if (f & 0x20000) {
                if (f & 0x10000) {
                    m2 = 0;
                    m0 = 1;
                    m1 = 0;
                } else {
                    m2 = 64;
                    m0 = 2;
                    m1 = 0;
                }
            }
            break;
        }
        case 1:
            move_in();
            break;
        case 2: {
            unsigned int f = DAT_004ea16c;
            if (!(f & 0x20000)) {
                if (f & 0x10000) {
                    m2 = 64;
                    m0 = 3;
                    m1 = 0;
                } else {
                    m2 = 0;
                    m0 = 0;
                    m1 = 0;
                    DAT_004ea16c &= 0xfffeffff;
                }
            }
            break;
        }
        default:
            move_out();
            break;
        }
    }
    if (m0)
        trans(m4);
}

#endif
