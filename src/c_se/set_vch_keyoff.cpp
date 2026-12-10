// Recovered from the retail tail call at 0x2297c0 (set_vch_keyoff).
//
// Records the two arguments in the voice-channel block and tail-calls the
// setter with a fixed type constant.

extern unsigned int g_4d8cc0;
extern unsigned int g_4d8cc8;
extern unsigned int g_4d8ccc;
extern int FUN_00148da0(unsigned int, unsigned int *, unsigned int);

extern "C" int set_vch_keyoff(unsigned int unused, unsigned int a, unsigned int b)
{
    g_4d8ccc = b;
    g_4d8cc8 = a;
    return FUN_00148da0(0x320000, &g_4d8cc0, b);
}
