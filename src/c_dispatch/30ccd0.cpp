typedef void (*FN)(void *, int);

extern FN table[] __attribute__((section(".sdata")));

extern "C" void func_30ccd0(void *a0, int a1, int index)
{
    table[index](a0, a1);
}
