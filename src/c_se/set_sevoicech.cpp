// Recovered from the retail tail call at 0x229800 (set_sevoicech).
//
// Same voice-channel block as set_vch_keyoff, with the SE voice-channel type.

extern unsigned int g_4d8cc0;
extern unsigned int g_4d8cc8;
extern unsigned int g_4d8ccc;
extern int FUN_00148830(unsigned int, unsigned int *, unsigned int);

extern "C" int set_sevoicech(unsigned int unused, unsigned int a, unsigned int b)
{
    g_4d8ccc = b;
    g_4d8cc8 = a;
    return FUN_00148830(0x60000, &g_4d8cc0, b);
}
