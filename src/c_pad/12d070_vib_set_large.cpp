// vib_set_large  0x12d070  (92 bytes)  from c_pad.cpp
// classPAD::vib_set_large.  Resolves a vibration-list record: index a 60-byte
// int table at +0xf24, use that id to index 508-byte records from +0x538, then
// call vib_list_set with the record at +70 - unless bit 21 of the global flag
// word at 0x4ea168 is set.
//
// The two-step base (`+0x538` then `+70` inside a separate expression) is
// required: folding 0x538+70 into one displacement loses retail's
// `addiu a1,a1,1336` before the branch and the `addiu a1,a1,70` delay slot.
// The forward declaration passes the incoming stack argument (unsigned short a4)
// straight through, which is why retail never stores it.

class PAD_VIB_LIST {
};

class classPAD {
public:
    void vib_set_large(int i, unsigned char a2, unsigned char a3,
                       unsigned short a4);
};

extern "C" void vib_list_set__8classPADFP12PAD_VIB_LISTUcUcUs(
    classPAD *, PAD_VIB_LIST *, unsigned char, unsigned char, unsigned short);

extern int DAT_004ea168;

void classPAD::vib_set_large(int i, unsigned char a2, unsigned char a3,
                             unsigned short a4)
{
    int n = *(int *)((char *)this + 0xf24 + i * 60);
    char *p = (char *)this + 0x538 + n * 508;
    if ((DAT_004ea168 & 0x200000) == 0) {
        vib_list_set__8classPADFP12PAD_VIB_LISTUcUcUs(
            this, (PAD_VIB_LIST *)(p + 70), a2, a3, a4);
    }
}
