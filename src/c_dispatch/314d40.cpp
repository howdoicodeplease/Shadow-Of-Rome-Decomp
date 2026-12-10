typedef void (*FN)(void *, int);

extern FN table[] __attribute__((section(".sdata")));

extern "C" void func_314d40(void *a0, int a1, int index)
{
    table[index](a0, a1);
}
