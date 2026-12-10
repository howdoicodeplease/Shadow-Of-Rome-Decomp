// calc_efc_set_connect_dir  0x1776d0  (112 bytes)  from c_effect.cpp
// calc_efc_set_connect_dir.  Accepts only direction codes whose bits 2-3 are
// 3; the low two bits then select a connection value: 3 returns the dword at
// +0x48 of the object at +0x40, 1 returns the packed 16-bit pair at +0xb0/+0xb2.
//
// The selection must be a switch over `x & 3` with case 1 listed before case 3:
// MWCC dispatches in reverse source order (3 then 1, as retail does) while
// laying the bodies out in source order.  The guard has to be the positive
// `== 3` form with the switch inside and one trailing `return 0`, so the false
// path and the switch default share retail's single zero block.
//
// The case-1 result is `q[0x58] | (q[0x59] << 16)`: putting the low half on the
// left is what gives retail's `lh v1,176` / `lh v0,178` register order.

class classEFFECT {
public:
    char pad0[0x40];
    char *m40;
};

unsigned int calc_efc_set_connect_dir(classEFFECT *p, unsigned char x)
{
    if (((x >> 2) & 3) == 3) {
        switch (x & 3) {
        case 1:
            {
                short *q = (short *)p->m40;
                return q[0x58] | (q[0x59] << 16);
            }
        case 3:
            return *(unsigned int *)(p->m40 + 0x48);
        }
    }
    return 0;
}
