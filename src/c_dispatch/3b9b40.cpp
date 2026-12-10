typedef void (*FN)(void *);

extern FN table[];

extern "C" void func_3b9b40(void *self)
{
    table[*(unsigned char *)((char *)self + 21)](self);
}
