typedef void (*FN)(void *);

extern FN table[] __attribute__((section(".sdata")));

extern "C" void func_3fca10(void *self)
{
    table[*(unsigned char *)((char *)self + 22)](self);
}
