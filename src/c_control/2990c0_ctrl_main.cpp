// Recovered from c_control.cpp: ctrl_main at 0x2990c0, 224 bytes.
// sibling clone of 0x1a6f70 weapon_main (tools/siblings.py)

#ifndef RECOVERED_CTRL_MAIN_CPP
#define RECOVERED_CTRL_MAIN_CPP

// Sibling clone of weapon_main (0x1a6f70) onto ctrl_main (0x2990c0) by tools/siblings.py.
// Calls, globals and immediates were mapped from the aligned retail code;
// check the substitutions (README.md) before trusting names.

// Recovered from c_weapon.cpp: ctrl_main at 0x1a6f70, 224 bytes.
// classCTRL::ctrl_main matched (group2), PTMF table

#ifndef RECOVERED_WEAPON_MAIN_CPP
#define RECOVERED_WEAPON_MAIN_CPP

// classCTRL::ctrl_main at 0x1a6f70 (c_weapon.cpp).

class classCTRL {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0;       // +0x14
    void ctrl_main(void);
    void ctrl_init(void);
    void ctrl_move(void);
    void ctrl_free(void);
    void ctrl_quit(void);
};

void classCTRL::ctrl_main(void)
{
    void (classCTRL::*weapon_main_tbl[4])(void) = {
        &classCTRL::ctrl_init,
        &classCTRL::ctrl_move,
        &classCTRL::ctrl_free,
        &classCTRL::ctrl_quit,
    };

    (this->*weapon_main_tbl[mRno0])();
}

#endif

#endif
