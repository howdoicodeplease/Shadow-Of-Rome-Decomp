class classPRIM_OT {
public:
    void entry(void* pPrim, unsigned int depth);
    unsigned char _pad[8];
    unsigned int* mpC_ot;
};
void classPRIM_OT::entry(void* pPrim, unsigned int depth)
{
    unsigned int old = mpC_ot[depth];
    mpC_ot[depth] = (unsigned int)pPrim;
    *(unsigned int*)pPrim = old | 0x80000000;
}
