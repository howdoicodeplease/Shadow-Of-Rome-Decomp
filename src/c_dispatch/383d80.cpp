typedef void (*FN)(void *);

extern FN table[] __attribute__((section(".sdata")));

extern "C" void func_383d80(void *self)
{
    table[*(unsigned char *)((char *)self + 20)](self);
}
