extern unsigned int g_4c8cc0;
extern unsigned int g_4c8cc8;
extern unsigned int g_4c8ccc;
extern unsigned int g_4c8cd0;
extern unsigned int g_4c8cd4;
extern unsigned int g_4c8cd8;
extern int FUN_00148830(unsigned int, unsigned int *);

extern "C" int set_effect(unsigned int unused, unsigned int flags, int a2,
                          int a3, int t0)
{
    if (flags & 0xff) {
        g_4c8cc8 = 1;
    } else {
        g_4c8cc8 = 0;
    }
    g_4c8ccc = a2;
    g_4c8cd0 = a3 << 8;
    g_4c8cd4 = t0 << 8;
    if (flags & 0x80000000u) {
        g_4c8cd8 = 0;
    } else {
        g_4c8cd8 = 1;
    }
    return FUN_00148830(0x140000, &g_4c8cc0);
}
