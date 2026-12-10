typedef void (*fn)(void *);
extern fn probe_table[64];
void probe(void *self)
{
    unsigned char idx = *(unsigned char *)((char *)self + 20);
    probe_table[idx](self);
}
