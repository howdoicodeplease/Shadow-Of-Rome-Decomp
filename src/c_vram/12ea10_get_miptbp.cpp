typedef struct pix_no pix_no;
class classTEX_HANDLE {
public:
    unsigned long get_miptbp(int pix_no);
};

unsigned long classTEX_HANDLE::get_miptbp(int pix_no)
{
    unsigned int* self = (unsigned int*)this;
    unsigned long uVar1;
    unsigned long *puVar2;
    unsigned int uVar3;

    uVar3 = (unsigned int)*(unsigned char *)((int)self + pix_no * 0x18 + 0x11);
    puVar2 = (unsigned long *)((int)self + (unsigned int)*(unsigned short *)((int)self + pix_no * 0x18 + 0x12) * 0x18);
    uVar1 = 0;
    if ((int)uVar3 > 0) {
        do {
            uVar3 = uVar3 - 1;
            uVar1 = uVar1 | *puVar2;
            puVar2 = puVar2 + -3;
        } while ((int)uVar3 > 0);
    }
    return uVar1;
}
