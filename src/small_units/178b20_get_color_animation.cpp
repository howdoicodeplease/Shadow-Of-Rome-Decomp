// get_color_animation  0x178b20  (120 B)  from efc_set_color.cpp
// Shared color-animation getter: call set_efc_set_color_animation(self, anm,
// sys ushort, flag byte, rgba), store into +0x20, then OR the base alpha
// from +0x90[8] when non-zero or copy it when zero.  The first call
// argument is self (not the +0x90 pointer).  Verified byte-exact.

extern "C" int set_efc_set_color_animation__FP11classEFFECTP16classEFC_COL_ANMUsUcUi(
    void *, void *, unsigned short, unsigned char, unsigned int);

extern "C" void get_color_animation__27classEFC_SET_GENERATOR_MAINFv(void *self)
{
    char *p = (char *)self;
    *(int *)(p + 0x20) =
        set_efc_set_color_animation__FP11classEFFECTP16classEFC_COL_ANMUsUcUi(
            p, (void *)(p + 0x98),
            *(unsigned short *)((char *)*(void **)(p + 0x90) + 0x36),
            *(unsigned char *)(p + 0xa5), 0);
    if (*(int *)(p + 0x20) != 0) {
        *(int *)(p + 0x20) |=
            *(unsigned int *)((char *)*(void **)(p + 0x90) + 8) & 0xff000000;
    } else {
        *(int *)(p + 0x20) =
            *(unsigned int *)((char *)*(void **)(p + 0x90) + 8);
    }
}
