// flag_bit_test  0x22df50  (128 B)  from c_em_ctrlcode.cpp
//
// DWARF: int classEM_CTRLCODE::flag_bit_test(long flag0, long flag1, int term)
//   long bit = flag0 & flag1;
//   switch (term) { case 0: if (bit == flag1) return 1; break; ... }
//   return 0;
//
// The two opt_rebuild pragmas stop MWCC from collapsing each `if (...) return 1;
// return 0;` pair into a branchless xor/sltu sequence; writing `break` instead
// of `return 0` in the cases lets all the failing paths share the trailing
// `return 0`, which is exactly retail's 0x22dfc0 block.  Verified byte-exact.

class classEM_CTRLCODE {
public:
    int flag_bit_test(long flag0, long flag1, int term);
};

#pragma opt_rebuildconditionals off
#pragma opt_rebuildlogicals off

int classEM_CTRLCODE::flag_bit_test(long flag0, long flag1, int term)
{
    long bit = flag0 & flag1;
    switch (term) {
    case 0:
        if (bit == flag1)
            return 1;
        break;
    case 1:
        if (bit != flag1)
            return 1;
        break;
    case 2:
        if (bit == 0)
            return 1;
        break;
    case 3:
        if (bit != 0)
            return 1;
        break;
    }
    return 0;
}
