// all_param_clear  0x1730b0  (128 bytes)  from c_hit.cpp
// classHIT::all_param_clear.  Applies the same per-record clear as param_clear
// to every live 192-byte work record: the 16-bit fields at 0x66/0x6a/0x6e, the
// 64-bit word at 0x78, 0x81, 0x84, 0x87, 0x8e, 0x88, 0xa0, 0xa4, 0xaa and the
// 64-bit word at 0xb8.

struct HIT_WORK {
    char pad[0x100];
};

class classHIT {
public:
    int mNum;
    int mBase;

    void all_param_clear();
};

void classHIT::all_param_clear()
{
    if (mNum == 0 || mBase == 0) {
        return;
    }
    HIT_WORK *p = (HIT_WORK *)mBase;
    int i;
    for (i = 0; i < mNum; i++) {
        *(unsigned short *)((char *)p + 0x66) = 0;
        *(unsigned short *)((char *)p + 0x6a) = 0;
        *(unsigned short *)((char *)p + 0x6e) = 0;
        *(unsigned long *)((char *)p + 0x78) = 0;
        *(unsigned char *)((char *)p + 0x81) = 0;
        *(unsigned short *)((char *)p + 0x84) = 0;
        *(unsigned char *)((char *)p + 0x87) = 0;
        *(unsigned short *)((char *)p + 0x8e) = 0;
        *(unsigned int *)((char *)p + 0x88) = 0;
        *(unsigned int *)((char *)p + 0xa0) = 0;
        *(unsigned int *)((char *)p + 0xa4) = 0;
        *(unsigned short *)((char *)p + 0xaa) = 0;
        *(unsigned long *)((char *)p + 0xb8) = 0;
        p = (HIT_WORK *)((char *)p + 192);
    }
}
