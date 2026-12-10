// com_attr_param_set  0x1bb190  (140 bytes)  from c_character.cpp
// classCHARACTER::com_attr_param_set.  Maps attribute bits 4-5 of the 64-bit
// flags word at +0x448 to a mode (0, 1 or 2), then ORs in the per-character,
// per-mode parameter from the 2-D table at 0x4375d0 indexed by the byte at
// 0x4be304.
//
// The table must be declared as `unsigned long DAT_004375d0[][3]` and indexed
// `[DAT_004be304][mode]`: the two-dimensional form makes MWCC compute row*24
// and mode*8 separately, exactly as retail does, while a flat
// `table[DAT * 3 + mode]` factors them into `(3*row + mode) << 3`.  The flags
// word is a class member so both `ld` and `sd` keep the 1096(a0) displacement.

class classCHARACTER {
public:
    char pad0[0x448];
    unsigned long m448;

    void com_attr_param_set();
};

extern unsigned char DAT_004be304;
extern unsigned long DAT_004375d0[][3];

void classCHARACTER::com_attr_param_set()
{
    int mode;
    switch (m448 & 0x30) {
    case 0:
        mode = 0;
        break;
    case 0x10:
        mode = 1;
        break;
    case 0x20:
        mode = 2;
        break;
    default:
        mode = 0;
        break;
    }
    m448 |= DAT_004375d0[DAT_004be304][mode];
}
