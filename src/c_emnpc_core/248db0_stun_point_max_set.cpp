class classEMNPC_CORE {
public:
    unsigned char pad0[0x380];
    short m380;
    short m382;
    unsigned char pad1[0x5e4 - 0x384];
    short m5e4;
    unsigned char pad2[0x784 - 0x5e6];
    short m784;
    short m786;
    short m788;
    void stun_point_max_set();
};

void classEMNPC_CORE::stun_point_max_set()
{
    int v = (m382 * 100) / m380;
    if (v >= 80) {
        m5e4 = m784;
    } else if (v >= 40) {
        m5e4 = m786;
    } else {
        m5e4 = m788;
    }
}
