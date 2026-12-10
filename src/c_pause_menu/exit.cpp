#ifndef RECOVERED_C_PAUSE_MENU_EXIT_CPP
#define RECOVERED_C_PAUSE_MENU_EXIT_CPP

// Partial declaration: the recovered member functions only. The
// retail data members of classPAUSE_MENU are not reconstructed here,
// because none of these functions touches one.
class classPAUSE_MENU {
public:
    void exit();
};

// Recovered from c_pause_menu.cpp: exit at 0x349380, 8 bytes, linkage exit__15classPAUSE_MENUFv, return void.
//
// Retail code: jr ra; delay slot 00000000.
// The retail function produced no code beyond the return, so
// the body is recorded as empty.
// Class data members are deliberately not declared, because this
// function touches none of them.

void classPAUSE_MENU::exit()
{
}

#endif
