typedef void (*FN)(void *);

extern FN table[];

extern "C" void func_353e60(void *self)
{
    table[*(unsigned char *)((char *)self + 21)](self);
}
