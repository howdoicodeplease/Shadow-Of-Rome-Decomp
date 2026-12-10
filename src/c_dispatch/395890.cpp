typedef void (*FN)(void *);

extern FN table[] __attribute__((section(".sdata")));

extern "C" void func_395890(void *self)
{
    table[*(unsigned char *)((char *)self + 1849)](self);
}
