typedef void (*FN)(void *);

extern FN table[];

extern "C" void func_383d20(void *self)
{
    table[*(unsigned char *)((char *)self + 21)](self);
}
