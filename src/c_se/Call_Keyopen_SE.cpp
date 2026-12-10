// Recovered from the retail tail call at 0x229ce0 (Call_Keyopen_SE).
//
// Opens the key SE channel with fixed arguments; every argument after the
// second is zero and is materialised by the callee's call site.

extern int FUN_0022ba60(unsigned int, unsigned int, unsigned int,
                        unsigned int, unsigned int, unsigned int);

extern "C" int Call_Keyopen_SE()
{
    return FUN_0022ba60(0x160c00, 0xfe00, 0, 0, 0, 0);
}
