// packet_malloc  0x1e8f00  (72 bytes)  from c_print.cpp
// classSYSTEM::packet_malloc.  Bumps a 16-byte-aligned heap cursor, returning
// the aligned start or null when the rounded end would pass the heap end.

class classSYSTEM {
public:
    char pad[0x2bfc];
    unsigned int mMalloc;
    unsigned int mMallocEnd;

    void *packet_malloc(unsigned int Size);
};

void *classSYSTEM::packet_malloc(unsigned int Size)
{
    unsigned int pMalloc = (mMalloc + 15) & ~15;
    Size = pMalloc + ((Size + 15) & ~15);
    if (mMallocEnd < Size) {
        return 0;
    }
    mMalloc = Size;
    return (void *)pMalloc;
}
