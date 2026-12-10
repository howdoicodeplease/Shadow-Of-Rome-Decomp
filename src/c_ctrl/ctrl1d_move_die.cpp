// Recovered from the retail tail call at 0x38c120 (ctrl1d_move_die).
//
// Sets the death state bytes on the object and tail-calls Se_kill with the
// object's channel base.

extern int Se_kill(unsigned int, unsigned int);

extern "C" int ctrl1d_move_die(void *self)
{
    *(unsigned char *)((char *)self + 20) = 2;
    *(unsigned char *)((char *)self + 21) = 0;
    *(unsigned char *)((char *)self + 22) = 0;
    *(unsigned char *)((char *)self + 23) = 0;
    return Se_kill(0x110c00, (unsigned int)self);
}
