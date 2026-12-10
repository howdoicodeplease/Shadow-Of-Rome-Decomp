struct WEP_TAIL {
    char pad0[0x384];
    unsigned int field384;
    char pad1[0xf];
    signed char flag397;
};

class classWEAPON {
public:
    void weapon_move_equip_reserved();
};

void classWEAPON::weapon_move_equip_reserved()
{
    unsigned int* self = (unsigned int*)this;
    WEP_TAIL* hdr = (WEP_TAIL*)self;

    if (((*(unsigned long *)(hdr->field384 + 0x20) & 0x2000000000000) == 0) &&
        (hdr->field384 = 0, hdr->flag397 != 0)) {
        hdr->flag397 = 0;
        *(unsigned char *)(((char*)self + 0x15)) = 0;
    }
    *(unsigned long *)(((char*)self + 0x20)) = *(unsigned long *)(((char*)self + 0x20)) | 0x20000000000000;
    return;
}
