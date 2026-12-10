typedef void (*FN)(void *, int);

extern FN table[];

extern "C" void func_25b5e0(void *a0, int a1, int index)
{
    table[index](a0, a1);
}
