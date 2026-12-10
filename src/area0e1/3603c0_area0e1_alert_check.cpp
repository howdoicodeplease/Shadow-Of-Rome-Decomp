// area0e1_alert_check  0x3603c0  (144 bytes)  from area0e1.cpp
// area0e1_alert_check.  Three-state alert ladder: state 0 advances to 1, state
// 1 advances to 2 and raises the global alert (markers at 0x4be2f8/0x4be2f9,
// bit 0x800 of the word at 0x4ea16c) when the enable byte at 0x552526 is set,
// state 2 is terminal.  Returns -1 only for the state-1 transition.
//
// `ret` must be initialised at entry (its `move v0,zero` lands in the first
// branch delay) and assigned -1 in the state-1 arm; a trailing `return 0`
// generates an extra zero block.  The state byte must be a class member so both
// stores fold to `sb ...,1(a0)`; a `(char *)p + 1` expression makes MWCC
// materialise the address once.

class classAREA {
public:
    char pad0[1];
    unsigned char m1;
};

extern unsigned char DAT_004be2f8;
extern unsigned char DAT_004be2f9;
extern unsigned char DAT_00552526;
extern unsigned int DAT_004ea16c;

int area0e1_alert_check(classAREA *p)
{
    int ret = 0;
    unsigned char s = p->m1;
    switch (s) {
    case 0:
        p->m1 = s + 1;
        break;
    case 1:
        if (DAT_00552526 != 0) {
            p->m1 = s + 1;
            DAT_004be2f8 = 2;
            DAT_004be2f9 = 3;
            DAT_004ea16c |= 0x800;
            ret = -1;
        }
        break;
    case 2:
        break;
    }
    return ret;
}
