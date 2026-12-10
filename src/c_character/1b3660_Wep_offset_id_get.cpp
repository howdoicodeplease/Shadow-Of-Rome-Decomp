#ifndef RECOVERED_C_CHARACTER_WEP_OFFSET_ID_GET_CPP
#define RECOVERED_C_CHARACTER_WEP_OFFSET_ID_GET_CPP

// Recovered from c_character.cpp: Wep_offset_id_get at 0x1b3660, 176 bytes.
// Switches on the low three bits of attr (as unsigned long, giving the
// dsll32/dsrl32 zero-extension); cases 0-3 return 0/1, 2/3, 4/5 or 6/7
// depending on mode, cases 5/6 return 8/9, and the default returns 0.  The
// mode cases must assign a ret variable that is returned after the switch,
// and the default must assign ret = 0, so case 4 and the default share the
// single zeroing block.  The compiler jump table is pinned in .rodata at
// 0x49e660.

int Wep_offset_id_get(unsigned int attr, int mode)
{
    int ret;

    switch (attr & 7UL) {
    case 0:
        if (mode == 0)
            ret = 0;
        else
            ret = 1;
        break;
    case 1:
        if (mode == 0)
            ret = 2;
        else
            ret = 3;
        break;
    case 2:
        if (mode == 0)
            ret = 4;
        else
            ret = 5;
        break;
    case 3:
        if (mode == 0)
            ret = 6;
        else
            ret = 7;
        break;
    case 5:
        ret = 8;
        break;
    case 6:
        ret = 9;
        break;
    default:
        ret = 0;
        break;
    }
    return ret;
}

#endif
