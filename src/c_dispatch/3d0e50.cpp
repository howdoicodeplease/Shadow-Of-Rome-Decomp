typedef void (*FN)(void *);

extern FN table[];

extern "C" void func_3d0e50(void *self)
{
    table[*(unsigned char *)((char *)self + 1848)](self);
}
