typedef void (*FN)(void *);

extern FN table[] __attribute__((section(".sdata")));

extern "C" void func_3bd260(void *self)
{
    unsigned char index = *(unsigned char *)((char *)self + 22);
    table[(unsigned short)(index - 32)](self);
}
