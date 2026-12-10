// Recovered from the retail tail call at 0x12e1d0 (chain).
//
// Writes a state byte and a word through the object's +0x180 pointer, then
// tail-calls SignalSema with the object's +0x19c word.  The +0x180 pointer is
// reloaded for the second store because the first store may alias the object.

extern int SignalSema(int);

extern "C" void chain(void *self, int value)
{
    *(unsigned char *)(*(unsigned int *)((char *)self + 0x180) + 4) = 2;
    *(int *)(*(unsigned int *)((char *)self + 0x180) + 20) = value;
    SignalSema(*(int *)((char *)self + 0x19c));
}
