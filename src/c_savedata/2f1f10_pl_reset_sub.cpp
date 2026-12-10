// pl_reset_sub  0x2f1f10  (144 bytes)  from c_savedata.cpp
// classSAVEDATA::pl_reset_sub.  Initialises the four 136-byte part records:
// clears the 8-byte word at +0xa98, sets the four shorts at +0xaa0..+0xaa6 to
// 2048 for i==0, 512 for i==1 and 1024 otherwise, clears the four bytes at
// +0xaa8..+0xaab, then advances to the next record.
//
// The base pointer must advance by 136 each iteration (retail increments a0 in
// the loop-back delay slot) and the 8-byte clear is the first statement so its
// store lands in the `bnez` delay slot.

class classSAVEDATA {
public:
    void pl_reset_sub();
};

void classSAVEDATA::pl_reset_sub()
{
    char *p = (char *)this;
    int i;
    for (i = 0; i < 4; i++) {
        *(unsigned long *)(p + 0xa98) = 0;
        if (i == 0) {
            *(unsigned short *)(p + 0xaa0) = 2048;
            *(unsigned short *)(p + 0xaa2) = 2048;
            *(unsigned short *)(p + 0xaa4) = 2048;
            *(unsigned short *)(p + 0xaa6) = 2048;
        }
        else if (i == 1) {
            *(unsigned short *)(p + 0xaa0) = 512;
            *(unsigned short *)(p + 0xaa2) = 512;
            *(unsigned short *)(p + 0xaa4) = 512;
            *(unsigned short *)(p + 0xaa6) = 512;
        }
        else {
            *(unsigned short *)(p + 0xaa0) = 1024;
            *(unsigned short *)(p + 0xaa2) = 1024;
            *(unsigned short *)(p + 0xaa4) = 1024;
            *(unsigned short *)(p + 0xaa6) = 1024;
        }
        *(unsigned char *)(p + 0xaa8) = 0;
        *(unsigned char *)(p + 0xaa9) = 0;
        *(unsigned char *)(p + 0xaaa) = 0;
        *(unsigned char *)(p + 0xaab) = 0;
        p += 136;
    }
}
