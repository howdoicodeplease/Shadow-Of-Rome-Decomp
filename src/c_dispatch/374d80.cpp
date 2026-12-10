typedef void (*FN)(void *);

extern FN table[];

extern "C" void func_374d80(void *self)
{
    unsigned char index = *(unsigned char *)((char *)self + 22);
    table[(unsigned short)(index - 32)](self);
}
