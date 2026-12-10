extern unsigned char DAT_004f8080;
extern int FUN_001d7cd0(unsigned char *, unsigned char *, unsigned int,
                        unsigned int, int, int);

extern "C" int indicate_area_act_atr_get(unsigned int unused, unsigned char *a1,
                                         unsigned int a2, unsigned int a3)
{
    unsigned char *base = a1;
    int value = *(short *)(base + 6);
    unsigned char *next = base + 16;
    return FUN_001d7cd0(&DAT_004f8080, next,
                        a2 & 0xff, a3 & 0xff, value, 2);
}
