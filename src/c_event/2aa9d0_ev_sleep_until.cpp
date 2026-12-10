class classEVENT {
public:
    int ev_sleep_until();
    int ev_camera_wait();
    char pad0[0x284];
    unsigned int m284;
    char pad1[0x2a0 - 0x288];
    unsigned short m2a0;
    char pad2[0x2b0 - 0x2a2];
    unsigned char *mp2b0;
    char pad3[0x2bc - 0x2b4];
    short m2bc;
    char pad4[0x3bc - 0x2be];
    int m3bc;
};

int classEVENT::ev_sleep_until()
{
    if ((m284 & 1) == 0) {
        m284 |= 1;
        unsigned char *p = mp2b0;
        short t = (short)(p[1] | (p[2] << 8));
        m2bc = (short)(t - m2a0);
        if (m2bc > 0) {
            goto DEC;
        }
        m2bc = 0;
    }
    else {
        short n = (short)(m2bc - 1);
        m2bc = n;
        if (n != 0) {
            goto DEC;
        }
    }
    m284 &= ~1;
    mp2b0 = mp2b0 + 3;
    return 1;
DEC:
    m3bc = m3bc - 1;
    return 0;
}
