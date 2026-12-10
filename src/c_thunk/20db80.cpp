extern unsigned char DAT_4ff610;

extern "C" int FUN_209c30(int, int, int, int, int, int, int, int);

extern "C" int func_20db80(int a0, int a1, int a2, int a3,
                      int t0, int t1, int t2, int t3)
{
    return FUN_209c30((int)(void *)&DAT_4ff610, a1, a2, a3, t0, t1, t2, t3);
}
