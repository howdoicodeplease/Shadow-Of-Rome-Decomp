// set_effect  0x229940  (128 bytes)  from c_snddrv.cpp
// classSNDDRV::set_effect.  Publishes the effect parameters: the 0xff flag
// becomes a 0/1 enable at 0x4c8cc8, the raw argument at 0x4c8ccc, two shifted
// values at 0x4c8cd0/0x4c8cd4, and bit 31 of the first argument gates a second
// 0/1 enable at 0x4c8cd8 before the routine tail-calls 0x148830(0x140000,
// &DAT_004c8cc0).
//
// The enable stores must be written with the condition inverted
// (`if ((a & 0xff) == 0) DAT = 0; else DAT = 1;`): the natural order makes MWCC
// put the true block on the fall-through, while retail keeps the 1-block out of
// line.  The upper flag is bit 31, not 0x8000 - retail materialises it with
// `lui v0,0x8000` and a register AND.

extern int DAT_004c8cc0;
extern int DAT_004c8cc8;
extern int DAT_004c8ccc;
extern int DAT_004c8cd0;
extern int DAT_004c8cd4;
extern int DAT_004c8cd8;

extern "C" void FUN_00148830(void *, void *);

class classSNDDRV {
public:
    void set_effect(unsigned int a, unsigned int b, unsigned int c,
                    unsigned int d);
};

void classSNDDRV::set_effect(unsigned int a, unsigned int b, unsigned int c,
                             unsigned int d)
{
    if ((a & 0xff) == 0) {
        DAT_004c8cc8 = 0;
    }
    else {
        DAT_004c8cc8 = 1;
    }
    DAT_004c8ccc = b;
    DAT_004c8cd0 = c << 8;
    DAT_004c8cd4 = d << 8;
    if ((a & 0x80000000) != 0) {
        DAT_004c8cd8 = 0;
    }
    else {
        DAT_004c8cd8 = 1;
    }
    FUN_00148830((void *)0x140000, &DAT_004c8cc0);
}
