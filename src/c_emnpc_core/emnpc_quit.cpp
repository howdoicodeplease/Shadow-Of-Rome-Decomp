class classWEAPON {
public:
    void weapon_quit();
};

class classEMNPC_CORE {
public:
    unsigned char pad0[0x14];
    int mStatus;
    unsigned char pad1[0x51c - 0x18];
    classWEAPON* mpWeapon[13];
    void emnpc_quit();
};

void classEMNPC_CORE::emnpc_quit()
{
    mStatus = 2;
    for (int i = 0; i < 13; i++) {
        if (mpWeapon[i] != 0) {
            mpWeapon[i]->weapon_quit();
        }
    }
}
