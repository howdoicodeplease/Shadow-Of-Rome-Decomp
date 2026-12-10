typedef void (*fn)(void *);
extern fn probe_table[64] __attribute__((section(".sdata")));
void probe(void *self)
{
    unsigned char idx = *(unsigned char *)((char *)self + 20);
    probe_table[idx](self);
}
