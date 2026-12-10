typedef void (*FN)(void *);

extern FN table[];

extern "C" void func_3af2d0(void *self)
{
    table[*(unsigned char *)((char *)self + 1849)](self);
}
