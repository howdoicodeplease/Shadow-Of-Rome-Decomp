extern unsigned char DAT_4c8cc0;

extern "C" int FUN_148830(int, int, int, int, int, int, int, int);

extern "C" int func_229820(int a0, int a1, int a2, int a3,
                      int t0, int t1, int t2, int t3)
{
    *(unsigned char *)((char *)a0 + 12660) = (unsigned char)a1;
    *(int *)((char *)77 + -29496) = (int)0;
    *(int *)((char *)77 + -29496) = (int)1;
    *(int *)((char *)77 + -29496) = (int)1;
    return FUN_148830(0, (int)(void *)&DAT_4c8cc0, a2, a3, t0, t1, t2, t3);
}
