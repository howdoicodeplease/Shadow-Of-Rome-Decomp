class classEMNPC_CORE {
public:
    unsigned char pad0[0x4cc];
    signed char m4cc;
    unsigned char pad1[0x524 - 0x4cd];
    int m524;
    unsigned char pad2[0x5d6 - 0x528];
    signed char m5d6;
    void damage_arrow_regulate();
};

void classEMNPC_CORE::damage_arrow_regulate()
{
    if (m4cc <= 1) {
        return;
    }
    if (m524 != 0) {
        m4cc = 2;
        return;
    }
    m4cc = 1;
    m5d6++;
}
