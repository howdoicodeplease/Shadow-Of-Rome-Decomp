typedef void (*FN)(void *);

extern FN table[];

extern "C" void func_3537e0(void *self)
{
    table[*(unsigned char *)((char *)self + 21)](self);
}
