extern "C" int ext_00125ba0(int, int, int);
extern unsigned char DAT_00551c00;
extern unsigned char DAT_00552f60;

class classSAVEDATA {
public:
    void Save_ContinueData(unsigned char flag);
};

void classSAVEDATA::Save_ContinueData(unsigned char flag)
{
    unsigned int* self = (unsigned int*)this;
    unsigned int uVar1;
    unsigned int uVar2;

    uVar2 = 1 << (flag & 0x1f);
    uVar1 = *(unsigned int *)(((unsigned int)((unsigned int)flag >> 5) << 2) + (int)self + 0x8a4);
    if ((uVar1 & uVar2) == 0) {
        *(unsigned int *)(((unsigned int)((unsigned int)flag >> 5) << 2) + (int)self + 0x8a4) = uVar1 | uVar2;
        ext_00125ba0((int)(&DAT_00552f60), (int)(&DAT_00551c00), (int)(0x1360));
    }
    return;
}
