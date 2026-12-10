// continue_condition_calc  0x28bf70  (88 bytes)  from c_emnpc_unit.cpp
// classEMNPC_UNIT::continue_condition_calc.  Walks a 16-byte-stride table of
// (mask, value) pairs, returning the value paired with the first mask that
// intersects the argument; 0 when the terminator is reached.
//
// The table is chosen by `type`: zero selects 0x526f40, non-zero 0x459b20.
// Retail materialises both bases with `lui`+`addiu` because they are symbol
// references, so the tables must stay extern arrays (built with --defsym)
// rather than integer constants; integer constants give `lui`+`ori`.  Writing
// the source as `if (type == 0) ... else ...` also matters: it makes the
// 0x526f40 arm fall through, exactly retail's `bnez a2` layout.

class classEMNPC_UNIT {
public:
    unsigned long continue_condition_calc(unsigned long mask, int type);
};

extern unsigned long DAT_00459b20[];
extern unsigned long DAT_00526f40[];

unsigned long classEMNPC_UNIT::continue_condition_calc(unsigned long mask,
                                                       int type)
{
    unsigned long *p;
    if (type == 0) {
        p = DAT_00526f40;
    }
    else {
        p = DAT_00459b20;
    }
    while (*p != 0) {
        if ((mask & *p) != 0) {
            return p[1];
        }
        p += 2;
    }
    return 0;
}
