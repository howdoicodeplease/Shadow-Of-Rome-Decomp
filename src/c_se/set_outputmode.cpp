extern unsigned int g_4c8cc0;
extern unsigned int g_4c8cc8;
extern int FUN_00148830(unsigned int, unsigned int *);

extern "C" int set_outputmode(char *self, int mode)
{
    *(unsigned char *)(self + 12660) = mode;
    switch (mode) {
    case 0:
        g_4c8cc8 = 0;
        break;
    case 1:
        g_4c8cc8 = 1;
        break;
    case 2:
        g_4c8cc8 = 1;
        break;
    }
    return FUN_00148830(0x150000, &g_4c8cc0);
}
