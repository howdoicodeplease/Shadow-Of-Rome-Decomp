typedef void (*FN)(void *);

extern FN table[];

extern "C" void func_3331f0(void *self)
{
    table[*(unsigned char *)((char *)self + 21)](self);
}
