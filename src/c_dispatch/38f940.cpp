typedef void (*FN)(void *);

extern FN table[];

extern "C" void func_38f940(void *self)
{
    table[*(unsigned char *)((char *)self + 1849)](self);
}
