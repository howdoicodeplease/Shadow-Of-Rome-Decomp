// Recovered from the retail tail call at 0x3edb50 (exit).
//
// The C runtime exit path forwards the status code and the fixed runtime
// descriptor to the common shutdown routine.

extern int FUN_0022ba60(unsigned int, unsigned int, unsigned int,
                        unsigned int, unsigned int, unsigned int);

extern "C" int exit(int status)
{
    return FUN_0022ba60(0x08000400, (unsigned int)status, 0, 0, 0, 0);
}
