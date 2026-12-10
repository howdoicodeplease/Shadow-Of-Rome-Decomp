typedef void (*FN)(void *);

extern FN table[];

extern "C" void func_3f0a30(void *self)
{
    table[*(unsigned char *)((char *)self + 21)](self);
}
