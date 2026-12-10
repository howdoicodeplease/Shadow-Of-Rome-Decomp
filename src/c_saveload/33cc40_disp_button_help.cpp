// Recovered from c_saveload.cpp: disp_button_help at 0x33cc40, 512 bytes.
// group3 clean C

#ifndef RECOVERED_DISP_BUTTON_HELP_CPP
#define RECOVERED_DISP_BUTTON_HELP_CPP

// classSAVELOAD::disp_button_help at 0x33cc40, 512 bytes (c_saveload.cpp).
// Prints the two button prompts at the bottom right of the save/load
// screen, right-aligned from x = 480: "select" (687) or "confirm" (679)
// depending on the mode, then "back" (682) to its left.

class classMESSAGE {
public:
    int get_print_size(int *, unsigned short, unsigned char, unsigned int);
    short mess_print(unsigned short, unsigned char, short, short, unsigned int, unsigned int, unsigned char);
};

class classSAVELOAD {
public:
    char _pad0[9];
    unsigned char mMode;            // +0x09
    void disp_button_help();
};

extern classMESSAGE DAT_004f0830;
extern unsigned char DAT_0055140f;

void classSAVELOAD::disp_button_help()
{
    int size[3];
    unsigned short x;
    unsigned char lang;

    if (mMode == 0 || mMode == 3) {
        return;
    }
    lang = DAT_0055140f ? 3 : 0;
    if (mMode == 1) {
        DAT_004f0830.get_print_size(size, 687, lang, 0xc88);
        x = 480 - (size[2] + 30);
        DAT_004f0830.mess_print(687, lang, x, 280, 0xc88, 0xfffffc, 96);
        DAT_004f0830.get_print_size(size, 682, lang, 0xc88);
        x = x - (size[2] + 30);
        DAT_004f0830.mess_print(682, lang, x, 280, 0xc88, 0xfffffc, 96);
    } else {
        DAT_004f0830.get_print_size(size, 679, lang, 0xc88);
        x = 480 - (size[2] + 30);
        DAT_004f0830.mess_print(679, lang, x, 280, 0xc88, 0xfffffc, 96);
        DAT_004f0830.get_print_size(size, 682, lang, 0xc88);
        x = x - (size[2] + 30);
        DAT_004f0830.mess_print(682, lang, x, 280, 0xc88, 0xfffffc, 96);
    }
}

#endif
