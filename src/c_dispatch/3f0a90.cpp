typedef void (*FN)(void *);

extern FN table[] __attribute__((section(".sdata")));

extern "C" void func_3f0a90(void *self)
{
    table[*(unsigned char *)((char *)self + 20)](self);
}
