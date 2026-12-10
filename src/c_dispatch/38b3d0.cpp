typedef void (*FN)(void *);

extern FN table[];

extern "C" void func_38b3d0(void *self)
{
    table[*(unsigned char *)((char *)self + 21)](self);
}
