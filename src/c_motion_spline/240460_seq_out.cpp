// seq_out  0x240460  (168 bytes)  from c_motion_spline.cpp
// classMOTION_SPLINE::seq_out.  Merges the selected motion words: bit 2 of the
// flags byte selects c, bit 1 selects b and bit 0 selects a (each ORed at the
// given index), then the low byte is replaced by the first non-null of
// c, b, a at the same index.
//
// The flags parameter is `unsigned char`, so MWCC materialises `flags & 0xff`
// once and tests 4, 2, 1 in that order.  The low byte is a separate `lbu` from
// `(char *)ptr + idx * 4`, and the `c`/`b`/`a` priority is an else-if chain.

class classMOTION_SPLINE {
public:
    unsigned int seq_out(unsigned int idx, unsigned int *a, unsigned int *b,
                         unsigned int *c, unsigned char flags);
};

unsigned int classMOTION_SPLINE::seq_out(unsigned int idx, unsigned int *a,
                                         unsigned int *b, unsigned int *c,
                                         unsigned char flags)
{
    unsigned int v = 0;
    if (flags & 4) {
        v |= c[idx];
    }
    if (flags & 2) {
        v |= b[idx];
    }
    if (flags & 1) {
        v |= a[idx];
    }
    v &= 0xffffff00;
    if (c != 0) {
        v |= *(unsigned char *)((char *)c + idx * 4);
    }
    else if (b != 0) {
        v |= *(unsigned char *)((char *)b + idx * 4);
    }
    else if (a != 0) {
        v |= *(unsigned char *)((char *)a + idx * 4);
    }
    return v;
}
