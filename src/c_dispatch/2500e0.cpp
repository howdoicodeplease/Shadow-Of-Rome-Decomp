typedef void (*FN)(void *);

extern FN table[];

extern "C" void func_2500e0(void *self)
{
    table[*(unsigned char *)((char *)self + 22)](self);
}
