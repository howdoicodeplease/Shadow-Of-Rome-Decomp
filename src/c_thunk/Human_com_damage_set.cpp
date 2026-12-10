extern "C" int FUN_001b95e0(int, int, int, int, long, long, long, long);

extern "C" int Human_com_damage_set(int a0, int a1, int a2, int a3,
                                    long t0, long t1, long t2, long t3)
{
    return FUN_001b95e0(a0, a1, a2, a3, t0, (signed char)t1, t2, t3);
}
