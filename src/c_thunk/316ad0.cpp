extern unsigned char DAT_4e8080;

extern "C" int FUN_1d7cd0(int, int, int, int, int, int, int, int);

extern "C" int func_316ad0(int a0, int a1, int a2, int a3,
                      int t0, int t1, int t2, int t3)
{
    return FUN_1d7cd0((int)(void *)&DAT_4e8080, (int)((char *)a1 + 16), a2, a3, *(short *)((char *)a1 + 6), 2, t2, t3);
}
