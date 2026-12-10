typedef void (*FN)(void *);

extern FN table[] __attribute__((section(".sdata")));

extern "C" void func_353d00(void *self)
{
    table[*(unsigned char *)((char *)self + 20)](self);
}
