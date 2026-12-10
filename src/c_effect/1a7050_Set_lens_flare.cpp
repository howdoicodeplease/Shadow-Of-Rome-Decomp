// Set_lens_flare  0x1a7050  (108 bytes)  from c_effect.cpp
// Set_lens_flare.  Allocates an EFC object through classEFC_SYS_COMMON::call
// with the id packed into bits 24-31 of the request, installs Efc08_Entry as
// its update function, sets flag bit 0 and clears the three state bytes/shorts.
//
// The object address 0x4e7490 must be an extern symbol (not a cast) so the
// first argument is materialised with `lui`+`addiu`, and the entry function is
// stored as a symbol address so the `lui`+`addiu` pair matches retail.

extern "C" void *call__19classEFC_SYS_COMMONFUl(void *, unsigned long);
extern "C" void Efc08_Entry__FP11classEFFECT(void *);
extern unsigned char DAT_004e7490[];

void *Set_lens_flare(unsigned char id)
{
    void *p = call__19classEFC_SYS_COMMONFUl(
        DAT_004e7490, ((unsigned long)id << 24) | 0x80006);
    if (p != 0) {
        *(void **)((char *)p + 0x34) = (void *)Efc08_Entry__FP11classEFFECT;
        *(unsigned short *)((char *)p + 0x10) |= 1;
        *(unsigned char *)((char *)p + 0x12) = 0;
        *(unsigned char *)((char *)p + 0x2c) = 0;
        *(unsigned short *)((char *)p + 0x28) = 0;
        return p;
    }
    return 0;
}
