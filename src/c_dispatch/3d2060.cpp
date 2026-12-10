typedef void (*FN)(void *);

extern FN table[] __attribute__((section(".sdata")));

extern "C" void func_3d2060(void *self)
{
    table[*(unsigned char *)((char *)self + 21)](self);
}
