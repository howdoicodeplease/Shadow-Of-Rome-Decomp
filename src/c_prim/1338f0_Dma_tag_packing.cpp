// Dma_tag_packing  0x1338f0  (104 bytes)  from c_prim.cpp
// Packs a DMA tag into pBase from the byte distance between pMem and pBase
// and the 28-bit address in pAdr.
//
//   Length = (pMem - pBase) / 16;
//   pBase->a = ((unsigned long)(Length - 1) | 0x20000000)
//            | (((unsigned long)pAdr & 0x0fffffff) << 32);
//   pBase->b low  dword = 0;
//   pBase->b high dword = (Length - 1) ? ((Length - 1) | 0x51000000) : 0;
//
// The first qword is written with `sd`, the second as two 32-bit stores.  The
// decisive detail is the 64-bit conversion order: `(unsigned long)qwc |
// 0x20000000UL` sign-extends qwc before the OR (retail's `dsll32/dsra32` on
// the raw Length-1), while `(unsigned long)(qwc | 0x20000000)` performs the
// 32-bit OR first and is seven words off.  The pAdr mask is 28 bits because
// the source masks the address before the <<32.

typedef struct QWORD {
    unsigned long a;
    unsigned long b;
} QWORD;

void Dma_tag_packing(QWORD *pMem, QWORD *pBase, QWORD *pAdr)
{
    int Length = ((char *)pMem - (char *)pBase) / 16;
    int qwc = Length - 1;
    pBase->a = ((unsigned long)qwc | 0x20000000UL)
             | (((unsigned long)pAdr & 0x0fffffffUL) << 32);
    *(unsigned int *)((char *)pBase + 8) = 0;
    if (qwc != 0)
        *(unsigned int *)((char *)pBase + 12) = qwc | 0x51000000;
    else
        *(unsigned int *)((char *)pBase + 12) = 0;
}
