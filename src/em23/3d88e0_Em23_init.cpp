// Em23_init  0x3d88e0  (304 bytes)  from em23.cpp
// classEMNPC_CORE initializer.  Runs Human_init, installs the em23 update
// pointers (em23_move, em23_damage, em23_damage_set, em23_die, em23_last_func),
// sets the condition/state words, runs Human_init_last and the weapon-supply
// init, programs the 0x567640 supply globals and the EM23 free-block bytes,
// then raises bit 6 on the motion spline and initialises the HP bar.
//
// The gp slot must be a pointer in .sdata and accessed directly
// (DAT_004b1fe4[...]) so the reloads after the stores stay.  The byte at +0x24
// and the short at +0x22 are written with the *chained* assignment
// `byte = short = 0`: the inner assignment has type short, so the outer byte
// store keeps retail's `dsll32 a1,zero,0x10; dsra32 a1,a1,0x10` 16-bit zero
// conversion.  A plain `byte = 0` or separate statements fold to `sb zero`
// and leave the function two instructions short.  Built with --gp 0x4b8a70.

extern unsigned char *DAT_004b1fe4 __attribute__((section(".sdata")));

extern "C" void Human_init(void *);
extern "C" void Human_init_last(void *);
extern "C" void weapon_supply_init(void *, unsigned char);
extern "C" void Hp_bar_init(unsigned char);

extern "C" void FUN_003d8870();
extern "C" void FUN_003d3ec0();
extern "C" void FUN_003d3f10();
extern "C" void FUN_003d35d0();
extern "C" void FUN_003d3430();

extern unsigned char DAT_00567640[];
extern unsigned char DAT_00567647;
extern unsigned int DAT_0056764c;
extern unsigned short DAT_00567654;
extern unsigned char DAT_00476fb0;

class classEMNPC_CORE;

void Em23_init(classEMNPC_CORE *pEm)
{
    DAT_004b1fe4 = (unsigned char *)((char *)pEm + 0x9a0);
    Human_init(pEm);
    *(void **)((char *)pEm + 0x698) = (void *)FUN_003d8870;
    *(void **)((char *)pEm + 0x69c) = (void *)FUN_003d3ec0;
    *(void **)((char *)pEm + 0x6c8) = (void *)FUN_003d3f10;
    *(void **)((char *)pEm + 0x6a0) = (void *)FUN_003d35d0;
    *(void **)((char *)pEm + 0x6b8) = (void *)FUN_003d3430;
    *(int *)((char *)pEm + 0xa24) = 5;
    *(int *)((char *)pEm + 0x710) &= 0xfff7ffff;
    *(unsigned long *)((char *)pEm + 0x448) |= 0x77000000000UL;
    *(unsigned char *)((char *)pEm + 0x67c) = 1;
    *(signed char *)((char *)pEm + 0x75e) = -1;
    Human_init_last(pEm);
    weapon_supply_init(DAT_00567640, 1);
    DAT_0056764c = (unsigned int)&DAT_00476fb0;
    DAT_00567647 = 0;
    DAT_00567654 = 1;
    DAT_004b1fe4[0x27] = 4;
    DAT_004b1fe4[0x25] = 4;
    DAT_004b1fe4[0x24] = *(short *)(DAT_004b1fe4 + 0x22) = 0;
    *(short *)(DAT_004b1fe4 + 0x06) = 120;
    unsigned int *pMo =
        (unsigned int *)*(unsigned int *)((char *)pEm + 0x21c);
    *(unsigned int *)((char *)pMo + 0x34) |= 0x40;
    Hp_bar_init(1);
}
