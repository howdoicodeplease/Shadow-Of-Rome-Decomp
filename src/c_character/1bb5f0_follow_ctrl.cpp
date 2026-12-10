class classCHARACTER {
public:
    unsigned char pad0[0x14];
    int field14;
    unsigned char pad1[0x20 - 0x18];
    unsigned long field20;
    unsigned long field28;
    unsigned char pad2[0x4de - 0x30];
    short field4de;
    unsigned char pad3[0x6cc - 0x4e0];
    int field6cc;
    void follow_ctrl();
};

void classCHARACTER::follow_ctrl()
{
    short v = field4de;
    if (v == 0) {
        return;
    }
    field4de = v - 1;
    if ((field28 & 0x400000000000UL) == 0 &&
        *(unsigned char *)(((char*)this + 1)) == 0) {
        field6cc = 0;
        field14 = *(unsigned char *)(&field14) + 0x600;
    }
    field20 = field20 | 0x400000000000UL;
}
