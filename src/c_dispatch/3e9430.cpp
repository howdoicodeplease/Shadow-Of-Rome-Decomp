typedef void (*FN)(void *);

extern FN table[];

extern "C" void func_3e9430(void *self)
{
    table[*(unsigned char *)((char *)self + 21)](self);
}
