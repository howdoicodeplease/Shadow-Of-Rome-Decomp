extern "C" int FUN_001e80c0(int);

extern "C" void entry(void *base, int unused, int value, int index)
{
    int *array = (int *)((char *)base + 672);
    int old = array[index];
    FUN_001e80c0(old);
    array[index] = value;
}
