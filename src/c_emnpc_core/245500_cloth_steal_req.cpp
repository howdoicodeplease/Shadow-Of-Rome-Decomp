class classEMNPC_CORE {
public:
    void cloth_steal_req();
    char pad0[0x4ce];
    unsigned char m4ce;
    char pad1[0x6d4 - 0x4cf];
    void (*m6d4)(classEMNPC_CORE *, int);
    char pad2[0x772 - 0x6d8];
    signed char m772;
};

void classEMNPC_CORE::cloth_steal_req()
{
    if (m6d4 == 0) {
        return;
    }
    if (m4ce == 0) {
        return;
    }
    if (m772 != 0) {
        return;
    }
    m6d4(this, 0);
    m4ce = 0;
    m772 = 1;
}
