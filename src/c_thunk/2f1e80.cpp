extern unsigned char DAT_551c00;
extern unsigned char DAT_5542c0;

extern "C" int FUN_125ba0(int, int, int, int, int, int, int, int);

extern "C" int func_2f1e80(int a0, int a1, int a2, int a3,
                      int t0, int t1, int t2, int t3)
{
    return FUN_125ba0((int)(void *)&DAT_5542c0, (int)(void *)&DAT_551c00, 4960, a3, t0, t1, t2, t3);
}
