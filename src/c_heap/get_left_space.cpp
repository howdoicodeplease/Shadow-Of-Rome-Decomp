#ifndef RECOVERED_C_HEAP_GET_LEFT_SPACE_CPP
#define RECOVERED_C_HEAP_GET_LEFT_SPACE_CPP

// Recovered from c_heap.cpp: classHEAP::get_left_space at 0x12c530, 52 bytes.
// Walks the free list and returns the largest block size, in 16-byte units.

struct HEAP_NODE {
    HEAP_NODE* next;            /* 0x00 */
    unsigned char pad[0x10];
    unsigned int size;          /* 0x14 */
};

class classHEAP {
public:
    unsigned char _pad4[4];
    HEAP_NODE* mpList;          /* 0x04 */
    unsigned int get_left_space();
};

unsigned int classHEAP::get_left_space()
{
    unsigned int best = 0;
    HEAP_NODE* p = mpList;
    do {
        if (best < p->size)
            best = p->size;
        p = p->next;
    } while (p != 0);
    return best << 4;
}

#endif
