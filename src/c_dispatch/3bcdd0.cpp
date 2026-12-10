typedef void (*FN)(void *);

extern FN table[];

extern "C" void func_3bcdd0(void *self)
{
    unsigned char index = *(unsigned char *)((char *)self + 22);
    table[(unsigned short)(index - 48)](self);
}
