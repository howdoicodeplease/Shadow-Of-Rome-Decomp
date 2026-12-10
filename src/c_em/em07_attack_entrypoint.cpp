// Recovered from the retail indirect tail call at 0x2e9630.
//
// Dispatches through a gp-relative table of function pointers with the two
// incoming arguments unchanged.  The table lives at gp-30268 (0x4b1434); the
// source declares it in .sdata so the compiler emits the gp-relative load.

typedef void (*FN)(void *, int);

extern FN table[] __attribute__((section(".sdata")));

extern "C" void em07_attack_entrypoint(void *a0, int a1, int index)
{
    table[index](a0, a1);
}
