// Recovered subset of the retail translation unit em49.cpp
// (producer "MW MIPS C Compiler").
//
// em49_emc_preset_func: DWARF PC range 0x3cb8e0..0x3cb8e8 (8 bytes),
// line row for source line 668, return type signed integer, linkage name
// em49_emc_preset_func__FP16classEM_CTRLCODEiiiii (a pointer to
// classEM_CTRLCODE followed by five ints). The formal-parameter records are
// empty because the parameters are unused, so the linkage name is the only
// recorded source of the signature; classEM_CTRLCODE stays forward-declared
// because the body never dereferences it.
//
// Retail code at 0x3cb8e0:
//   3cb8e0: 03e00008  jr   ra
//   3cb8e4: 0000102d  move v0,zero
//
// The unused parameters carry no code, so only the constant zero return has
// to be reproduced.

class classEM_CTRLCODE;

int em49_emc_preset_func(classEM_CTRLCODE* pCode,
                         int arg1, int arg2, int arg3, int arg4, int arg5)
{
    return 0;
}
