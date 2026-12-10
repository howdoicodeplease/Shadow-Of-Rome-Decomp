class classWEAPON {
public:
    void weapon_quit();
};

class classACTOR {
public:
    unsigned char m0;
    unsigned char pad0[0x51c - 1];
    classWEAPON* mpWeapon[13];
    void actor_erase();
};

void classACTOR::actor_erase()
{
    m0 = 8;
    for (int i = 0; i < 13; i++) {
        if (mpWeapon[i] != 0) {
            mpWeapon[i]->weapon_quit();
        }
    }
}
