// target_unlock  0x235180  (176 bytes)  from c_em_controller.cpp
// classEM_CONTROLLER::target_unlock.  Clears the lock bits from the three
// 16-bit masks at +0x704/+0x706/+0x708 using `~mask`, then clears the eight
// work pointers at +0x69c/+0x6a4/+0x6a8/+0x6ac/+0x6b0/+0x6e0/+0x6a0/+0x6e4
// for mask bits 1, 2, 0x40, 4, 8, 0x80, 0x100 and 0x200.
//
// `keep` is an `unsigned short` so MWCC emits the `nor` + `andi 0xffff` pair
// once and reuses it for all three masks.

class classEM_CONTROLLER {
public:
    char pad0[0x69c];
    int m69c;
    int m6a0;
    int m6a4;
    int m6a8;
    int m6ac;
    int m6b0;
    char pad1[0x6e0 - 0x6b4];
    int m6e0;
    int m6e4;
    char pad2[0x704 - 0x6e8];
    unsigned short m704;
    unsigned short m706;
    unsigned short m708;

    void target_unlock(int mask);
};

void classEM_CONTROLLER::target_unlock(int mask)
{
    unsigned short keep = (unsigned short)~mask;
    m708 &= keep;
    m704 &= keep;
    m706 &= keep;
    if ((mask & 1) != 0) {
        m69c = 0;
    }
    if ((mask & 2) != 0) {
        m6a4 = 0;
    }
    if ((mask & 0x40) != 0) {
        m6a8 = 0;
    }
    if ((mask & 4) != 0) {
        m6ac = 0;
    }
    if ((mask & 8) != 0) {
        m6b0 = 0;
    }
    if ((mask & 0x80) != 0) {
        m6e0 = 0;
    }
    if ((mask & 0x100) != 0) {
        m6a0 = 0;
    }
    if ((mask & 0x200) != 0) {
        m6e4 = 0;
    }
}
