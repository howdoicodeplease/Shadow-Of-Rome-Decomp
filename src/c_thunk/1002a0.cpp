extern unsigned char DAT_4b0930;
extern unsigned char DAT_4b093c;
extern unsigned char DAT_4b0a10;

extern "C" int FUN_100330(int, int, int, int, int, int, int, int);

extern "C" int func_1002a0(int a0, int a1, int a2, int a3,
                      int t0, int t1, int t2, int t3)
{
    return FUN_100330((int)(void *)&DAT_4b0930, (int)(void *)&DAT_4b093c, (int)(void *)&DAT_4b0a10, (int)(void *)&DAT_4b0a10, t0, t1, t2, t3);
}
