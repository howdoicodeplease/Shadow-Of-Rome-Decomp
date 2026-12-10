extern "C" int FUN_0012cd40(char *, int, int, int, int, short, short, int);

extern "C" int analog_cross_get(char *self, int a1, int a2, int a3, int t0,
                                short t1, int unused2, int t3)
{
    int value = *(int *)(self + a1 * 60 + 3876);
    short cross = *(unsigned char *)(self + value * 508 + 1285);
    if (t1 == 0) {
        t1 = 1;
    }
    return FUN_0012cd40(self, a1, a2, a3, t0, t1, cross, t3);
}
