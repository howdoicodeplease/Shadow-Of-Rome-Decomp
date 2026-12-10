// Recovered from c_weapon.cpp: weapon_main at 0x1a6f70, 224 bytes.
// classWEAPON::weapon_main matched (group2), PTMF table

#ifndef RECOVERED_WEAPON_MAIN_CPP
#define RECOVERED_WEAPON_MAIN_CPP

// classWEAPON::weapon_main at 0x1a6f70 (c_weapon.cpp).

class classWEAPON {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0;       // +0x14
    void weapon_main(void);
    void weapon_init(void);
    void weapon_move(void);
    void weapon_free(void);
    void weapon_quit(void);
};

void classWEAPON::weapon_main(void)
{
    void (classWEAPON::*weapon_main_tbl[4])(void) = {
        &classWEAPON::weapon_init,
        &classWEAPON::weapon_move,
        &classWEAPON::weapon_free,
        &classWEAPON::weapon_quit,
    };

    (this->*weapon_main_tbl[mRno0])();
}

#endif
