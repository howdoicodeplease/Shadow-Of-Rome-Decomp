extern "C" int FUN_00235380(long long, int);

extern "C" int om_search_opt01(void *unused, char *a1, unsigned int a2)
{
    long long mask = *(long long *)(a1 + 32) | *(long long *)(a1 + 40);
    int result = FUN_00235380(mask, 0);
    return (result & a2) != 0;
}
