typedef void (*FN)(void *);

extern FN table[];

extern "C" void func_383ce0(void *self)
{
    *(unsigned char *)((char *)self + 24) = 0;
    *(unsigned char *)((char *)self + 21) = 1;
    *(unsigned char *)((char *)self + 22) = 0;
    *(unsigned char *)((char *)self + 23) = 0;
    table[*(unsigned char *)((char *)self + 21)](self);
}
