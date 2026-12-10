class classENEMY_MAN {
public:
    unsigned char pad[0x14];
    short m14;
    unsigned char pad2[2];
    unsigned int m18;
    void suspicion_history_make();
};

void classENEMY_MAN::suspicion_history_make()
{
    m18 *= 2;
    unsigned int bit;
    if (m14 >= 3) {
        bit = 1;
    } else {
        bit = 0;
    }
    m18 |= bit;
}
