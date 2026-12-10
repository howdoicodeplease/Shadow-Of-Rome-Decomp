typedef void (*FN)(void *);

extern FN table[] __attribute__((section(".sdata")));

extern "C" void func_38afe0(void *self)
{
    table[*(unsigned char *)((char *)self + 20)](self);
}
