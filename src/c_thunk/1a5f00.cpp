extern unsigned char DAT_4e69e0;

extern "C" int FUN_16f030(int, int, int, int, int, int, int, int);

extern "C" int func_1a5f00(int a0, int a1, int a2, int a3,
                      int t0, int t1, int t2, int t3)
{
    *(unsigned char *)((char *)a0 + 1274) = (unsigned char)255;
    return FUN_16f030((int)(void *)&DAT_4e69e0, a0, a2, a3, t0, t1, t2, t3);
}
