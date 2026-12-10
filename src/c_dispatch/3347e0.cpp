typedef void (*FN)(void *);

extern FN table[];

extern "C" void func_3347e0(void *self)
{
    table[*(unsigned char *)((char *)self + 20)](self);
}
