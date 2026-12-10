// Recovered from the retail tail call at 0x22acf0 (Se_kill).
//
// The first argument is the address of a data object at 0x504cc0, the second
// is the caller's first argument rounded down to a 256-byte boundary with the
// low nibble set, and the third is the caller's second argument.

extern unsigned char DAT_00504cc0;
extern int FUN_00229210(unsigned char *, unsigned int, unsigned int);

int Se_kill(unsigned int a, unsigned int b)
{
    return FUN_00229210(&DAT_00504cc0, (a & 0xffffff00u) | 0xf, b);
}
