typedef void (*FN)(void *);

extern FN table[];

extern "C" void func_2a6990(void *self)
{
    table[*(unsigned char *)((char *)self + 21)](self);
}
