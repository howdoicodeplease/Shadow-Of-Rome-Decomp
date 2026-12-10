class classEMNPC_CORE {
public:
    unsigned char pad0[0x38];
    unsigned long m38;
    unsigned char pad1[0x77d - 0x40];
    unsigned char m77d;
    unsigned char m77e;
    void die_count_up();
};

void classEMNPC_CORE::die_count_up()
{
    if (m77e > 0) {
        if (!(m38 & 0x400000000UL)) {
            goto out;
        }
        m77d = 1;
        if (m77e < 255) {
            m77e++;
        }
        goto out;
    }
    m77e = 1;
out:
    return;
}
