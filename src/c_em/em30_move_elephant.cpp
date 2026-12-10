typedef void (*FN)(void *);

extern FN table[];

extern "C" void em30_move_elephant(char *self)
{
    *(signed char *)(self + 1840) |= 1;
    table[*(unsigned char *)(self + 1849)](self);
}
