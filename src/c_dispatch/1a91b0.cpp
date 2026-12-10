typedef void (*FN)(void *);

extern FN table[];

extern "C" void func_1a91b0(void *self)
{
    table[*(unsigned char *)((char *)self + 22)](self);
}
