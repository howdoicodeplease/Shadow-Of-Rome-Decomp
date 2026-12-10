extern "C" int FUN_003e8e90(int, int, int, int);

extern "C" int Set_punch_smoke(int a0, int a1)
{
    int result = FUN_003e8e90((a1 + 9) & 0xffff, 0, 2048, a0);
    return result != 0;
}
