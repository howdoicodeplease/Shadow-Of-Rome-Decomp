// set_color_animation  0x178aa0  (120 B)  from efc_set_color.cpp
// Shared color-animation setter: call set_efc_set_color_animation(self, anm,
// sys ushort, flag byte, rgba), store into +0x20, then OR the base alpha
// from +0x90[8] when non-zero or copy it when zero.  The first call
// argument is self (not the +0x90 pointer).  Verified byte-exact.

extern "C" int set_efc_set_color_animation__FP11classEFFECTP16classEFC_COL_ANMUsUcUi(
    void *, void *, unsigned short, unsigned char, unsigned int);

extern "C" void set_color_animation__20classEFC_SET_POLYGONFUi(void *self, unsigned int rgba)
{
    char *p = (char *)self;
    *(int *)(p + 0x20) =
        set_efc_set_color_animation__FP11classEFFECTP16classEFC_COL_ANMUsUcUi(
            p, (void *)(p + 0xa0),
            *(unsigned short *)((char *)*(void **)(p + 0x90) + 0x2e),
            *(unsigned char *)(p + 0x95), rgba);
    if (*(int *)(p + 0x20) != 0) {
        *(int *)(p + 0x20) |=
            *(unsigned int *)((char *)*(void **)(p + 0x90) + 8) & 0xff000000;
    } else {
        *(int *)(p + 0x20) =
            *(unsigned int *)((char *)*(void **)(p + 0x90) + 8);
    }
}
