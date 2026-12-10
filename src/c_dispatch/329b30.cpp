typedef void (*FN)(void *);

extern FN table[];

extern "C" void func_329b30(void *self)
{
    table[*(unsigned char *)((char *)self + 21)](self);
}
