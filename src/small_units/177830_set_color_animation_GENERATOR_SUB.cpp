// set_color_animation GENERATOR_SUB  0x177830  (124 B)  from efc_set_color.cpp
// Same color-animation template as the other setters, but the sys/alpha base is
// read from the MAIN object +0x90 while the zero case copies MAIN+0x20.  The
// ANM/flags come from the SUB object (+0xa0, +0xab).  Verified byte-exact.

extern "C" int set_efc_set_color_animation__FP11classEFFECTP16classEFC_COL_ANMUsUcUi(
    void *, void *, unsigned short, unsigned char, unsigned int);

extern "C" void set_color_animation__26classEFC_SET_GENERATOR_SUBFP27classEFC_SET_GENERATOR_MAINUi(
    void *sub_, void *main_, unsigned int rgba)
{
    char *sub = (char *)sub_;
    char *main = (char *)main_;
    *(int *)(sub + 0x20) =
        set_efc_set_color_animation__FP11classEFFECTP16classEFC_COL_ANMUsUcUi(
            sub, (void *)(sub + 0xa0),
            *(unsigned short *)((char *)*(void **)(main + 0x90) + 0x36),
            *(unsigned char *)(sub + 0xab), rgba);
    if (*(int *)(sub + 0x20) != 0) {
        *(int *)(sub + 0x20) |=
            *(unsigned int *)((char *)*(void **)(main + 0x90) + 8) & 0xff000000;
    } else {
        *(int *)(sub + 0x20) = *(int *)(main + 0x20);
    }
}
