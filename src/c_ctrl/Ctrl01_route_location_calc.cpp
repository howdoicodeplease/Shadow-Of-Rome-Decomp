extern int FUN_0029b960(int, int, int, int, int);

extern "C" int Ctrl01_route_location_calc(char *a0, int a1, int a2, int a3)
{
    int value = *(short *)(a0 + 98);
    char *p = a0 + 64;
    char *q = (char *)a1 + 64;
    return FUN_0029b960((int)p, value, (int)q, a2, a3);
}
