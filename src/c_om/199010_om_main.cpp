// Recovered from c_om.cpp: om_main at 0x199010, 224 bytes.
// sibling clone of 0x1a6f70 weapon_main (tools/siblings.py)

#ifndef RECOVERED_OM_MAIN_CPP
#define RECOVERED_OM_MAIN_CPP

// Sibling clone of weapon_main (0x1a6f70) onto om_main (0x199010) by tools/siblings.py.
// Calls, globals and immediates were mapped from the aligned retail code;
// check the substitutions (README.md) before trusting names.

// Recovered from c_weapon.cpp: om_main at 0x1a6f70, 224 bytes.
// classOM::om_main matched (group2), PTMF table

#ifndef RECOVERED_WEAPON_MAIN_CPP
#define RECOVERED_WEAPON_MAIN_CPP

// classOM::om_main at 0x1a6f70 (c_weapon.cpp).

class classOM {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0;       // +0x14
    void om_main(void);
    void core_init(void);
    void core_move(void);
    void core_free(void);
    void core_quit(void);
};

void classOM::om_main(void)
{
    void (classOM::*weapon_main_tbl[4])(void) = {
        &classOM::core_init,
        &classOM::core_move,
        &classOM::core_free,
        &classOM::core_quit,
    };

    (this->*weapon_main_tbl[mRno0])();
}

#endif

#endif
