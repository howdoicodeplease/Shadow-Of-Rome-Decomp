typedef void (*FN)(void *);

extern FN table[];

extern "C" void func_3833b0(void *self)
{
    *(unsigned char *)((char *)self + 20) = 1;
    *(unsigned char *)((char *)self + 21) = 0;
    *(unsigned char *)((char *)self + 22) = 0;
    *(unsigned char *)((char *)self + 23) = 0;
    table[*(unsigned char *)((char *)self + 21)](self);
}
