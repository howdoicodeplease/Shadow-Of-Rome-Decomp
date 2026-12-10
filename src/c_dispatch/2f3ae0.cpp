typedef void (*FN)(void *);

extern FN table[];

extern "C" void func_2f3ae0(void *self)
{
    table[*(unsigned char *)((char *)self + 21)](self);
}
