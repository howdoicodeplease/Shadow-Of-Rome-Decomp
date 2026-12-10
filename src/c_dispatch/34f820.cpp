typedef void (*FN)(void *);

extern FN table[];

extern "C" void func_34f820(void *self)
{
    table[*(unsigned char *)((char *)self + 21)](self);
}
