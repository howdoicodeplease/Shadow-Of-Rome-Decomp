class classEMNPC_CORE {
public:
    void helmet_steal_req();
    char pad0[0x4cf];
    unsigned char m4cf;
    char pad1[0x6d4 - 0x4d0];
    void (*m6d4)(classEMNPC_CORE *, int);
    char pad2[0x773 - 0x6d8];
    signed char m773;
};

void classEMNPC_CORE::helmet_steal_req()
{
    if (m6d4 == 0) {
        return;
    }
    if (m4cf == 0) {
        return;
    }
    if (m773 != 0) {
        return;
    }
    m6d4(this, 1);
    m4cf = 0;
    m773 = 1;
}
