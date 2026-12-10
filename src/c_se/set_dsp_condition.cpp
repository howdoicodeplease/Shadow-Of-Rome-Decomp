// Recovered from the retail tail call at 0x2297e0 (set_dsp_condition).
//
// Same voice-channel block as set_vch_keyoff, with the DSP condition constant.

extern unsigned int g_4d8cc0;
extern unsigned int g_4d8cc8;
extern unsigned int g_4d8ccc;
extern int FUN_00148da0(unsigned int, unsigned int *, unsigned int);

extern "C" int set_dsp_condition(unsigned int unused, unsigned int a, unsigned int b)
{
    g_4d8ccc = b;
    g_4d8cc8 = a;
    return FUN_00148da0(0x330000, &g_4d8cc0, b);
}
