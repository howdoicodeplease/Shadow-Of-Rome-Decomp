typedef void (*FN)(void *);

extern FN table[];

extern "C" void func_3f08a0(void *self)
{
    table[*(unsigned char *)((char *)self + 20)](self);
}
