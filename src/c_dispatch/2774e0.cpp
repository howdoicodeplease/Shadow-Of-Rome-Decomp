typedef void (*FN)(void *);

extern FN table[];

extern "C" void func_2774e0(void *self)
{
    table[*(unsigned char *)((char *)self + 22)](self);
}
