extern "C" void retail_Dma_ot_entry__FPvPvPv(void*, void*, void*);

class classDISPLAY_LIST {
public:
    void entry_interrupt(void* pInter, void* pStart, void* pEnd, unsigned int depth);
};

void classDISPLAY_LIST::entry_interrupt(void* pInter, void* pStart, void* pEnd, unsigned int depth)
{
    unsigned int* self = (unsigned int*)this;

    retail_Dma_ot_entry__FPvPvPv((void*)(pInter), (void*)(pStart), (void*)(pEnd));
    if (((void **)((char *)self + 0x2a0))[depth] == pInter) {
        ((void **)((char *)self + 0x2a0))[depth] = pEnd;
    }
    return;
}
