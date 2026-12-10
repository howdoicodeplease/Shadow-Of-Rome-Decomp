extern "C" int FUN_16dfc0(int, int, int, int, int, int, int, int);

extern "C" int func_16e0f0(int a0, int a1, int a2, int a3,
                      int t0, int t1, int t2, int t3)
{
    *(unsigned char *)((char *)a1 + 0) = (unsigned char)0;
    *(short *)((char *)a1 + 6) = (short)3;
    *(unsigned char *)((char *)a1 + 1) = (unsigned char)a2;
    *(unsigned char *)((char *)a1 + 2) = (unsigned char)a3;
    *(unsigned char *)((char *)a1 + 3) = (unsigned char)t0;
    *(unsigned char *)((char *)a1 + 4) = (unsigned char)t1;
    *(unsigned char *)((char *)a1 + 8) = (unsigned char)255;
    *(unsigned char *)((char *)a1 + 9) = (unsigned char)255;
    *(unsigned char *)((char *)a1 + 10) = (unsigned char)255;
    *(unsigned char *)((char *)a1 + 11) = (unsigned char)255;
    *(unsigned char *)((char *)a1 + 20) = (unsigned char)0;
    *(unsigned char *)((char *)a1 + 21) = (unsigned char)0;
    *(unsigned char *)((char *)a1 + 22) = (unsigned char)0;
    *(unsigned char *)((char *)a1 + 23) = (unsigned char)0;
    *(int *)((char *)a1 + 12) = (int)-1;
    return FUN_16dfc0(a0, a1, a2, a3, t0, t1, t2, t3);
}
