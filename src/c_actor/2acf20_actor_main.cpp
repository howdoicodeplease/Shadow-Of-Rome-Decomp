// Recovered from c_actor.cpp: actor_main at 0x2acf20, 224 bytes.
// sibling clone of 0x1a6f70 weapon_main (tools/siblings.py)

#ifndef RECOVERED_ACTOR_MAIN_CPP
#define RECOVERED_ACTOR_MAIN_CPP

// Sibling clone of weapon_main (0x1a6f70) onto actor_main (0x2acf20) by tools/siblings.py.
// Calls, globals and immediates were mapped from the aligned retail code;
// check the substitutions (README.md) before trusting names.

// Recovered from c_weapon.cpp: actor_main at 0x1a6f70, 224 bytes.
// classACTOR::actor_main matched (group2), PTMF table

#ifndef RECOVERED_WEAPON_MAIN_CPP
#define RECOVERED_WEAPON_MAIN_CPP

// classACTOR::actor_main at 0x1a6f70 (c_weapon.cpp).

class classACTOR {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0;       // +0x14
    void actor_main(void);
    void actor_init(void);
    void actor_move(void);
    void actor_erase(void);
    void actor_nouse(void);
};

void classACTOR::actor_main(void)
{
    void (classACTOR::*weapon_main_tbl[4])(void) = {
        &classACTOR::actor_init,
        &classACTOR::actor_move,
        &classACTOR::actor_erase,
        &classACTOR::actor_nouse,
    };

    (this->*weapon_main_tbl[mRno0])();
}

#endif

#endif
