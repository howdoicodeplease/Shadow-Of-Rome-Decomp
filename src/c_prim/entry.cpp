class classPRIM_OT { public: void entry(void* pPrim); unsigned char _pad[8]; unsigned int* mpC_ot; };
void classPRIM_OT::entry(void* pPrim)
{
    unsigned int old = *mpC_ot;
    *mpC_ot = (unsigned int)pPrim;
    *(unsigned int*)pPrim = old | 0x80000000;
}
