class classEVENT {
public:
    int ev_sleep();
    char pad0[0x284];
    unsigned int m284;
    char pad1[0x2b0 - 0x288];
    unsigned char *mp2b0;
    char pad2[0x2bc - 0x2b4];
    short m2bc;
    char pad3[0x3bc - 0x2be];
    int m3bc;
};

int classEVENT::ev_sleep()
{
    if ((m284 & 1) == 0) {
        m284 |= 1;
        unsigned char *p = mp2b0;
        m2bc = (short)(p[1] | (p[2] << 8));
    }
    else {
        short cnt = m2bc;
        if (cnt < 0) {
            return 0;
        }
        short n = cnt - 1;
        m2bc = n;
        if (n == 0) {
            m284 &= ~1;
            mp2b0 = mp2b0 + 3;
            return 1;
        }
    }
    m3bc = m3bc - 1;
    return 0;
}
