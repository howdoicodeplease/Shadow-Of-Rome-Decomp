// vib_set_small  0x12d000  (100 bytes)  from c_pad.cpp
// classPAD::vib_set_small.  Same record resolution as vib_set_large, but the
// call uses the small vibration list at record+6 with kind/count 1/1 and the
// caller's unsigned short as the fifth argument.
//
// The fifth argument reaches vib_list_set in t0 (the EE ABI's fifth argument
// register); MWCC saves the incoming a2 there before overwriting a2 with the
// constant 1.  Keep the parameters in this order so that copy happens.

class PAD_VIB_LIST {
};

class classPAD {
public:
    void vib_set_small(int i, unsigned short a2);
};

extern "C" void vib_list_set__8classPADFP12PAD_VIB_LISTUcUcUs(
    classPAD *, PAD_VIB_LIST *, unsigned char, unsigned char, unsigned short);

extern int DAT_004ea168;

void classPAD::vib_set_small(int i, unsigned short a2)
{
    int n = *(int *)((char *)this + 0xf24 + i * 60);
    char *p = (char *)this + 0x538 + n * 508;
    if ((DAT_004ea168 & 0x200000) == 0) {
        vib_list_set__8classPADFP12PAD_VIB_LISTUcUcUs(
            this, (PAD_VIB_LIST *)(p + 6), 1, 1, a2);
    }
}
