// vib_reset  0x12d0d0  (120 bytes)  from c_pad.cpp
// classPAD::vib_reset.  Looks up the pad slot index at this + 0xf24 +
// virtual_pad_no*60, forms the PAD_INFO pointer at this + idx*508 + 0x500,
// zeroes a six-byte local buffer and calls the vibration update with
// (pInfo->m14 >> 2, pInfo->m14 & 3, buffer).
//
// The six-byte local must be a real `unsigned char vib_data[6] = {0,...}`
// initializer: MWCC lowers it to the six-store loop with the null guard at
// 0x12d104 exactly as retail does.  The pad-info lookup stays in raw pointer
// arithmetic so the 60/508 strides and the 0xf24/0x500 bases are not folded.

class classPAD {
public:
    void vib_reset(int virtual_pad_no);
};

class PAD_INFO {
public:
    char pad14[0x14];
    int m14;
};

extern "C" void FUN_0012d748(int, int, unsigned char *);

void classPAD::vib_reset(int virtual_pad_no)
{
    int idx = *(int *)((char *)this + virtual_pad_no * 60 + 0xf24);
    PAD_INFO *pInfo = (PAD_INFO *)((char *)this + idx * 508 + 0x500);
    unsigned char vib_data[6] = {0, 0, 0, 0, 0, 0};
    FUN_0012d748(pInfo->m14 >> 2, pInfo->m14 & 3, vib_data);
}
