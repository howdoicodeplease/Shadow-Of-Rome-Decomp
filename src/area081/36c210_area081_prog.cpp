// Recovered from area081.cpp: area081_prog at 0x36c210, 340 bytes.
// inline_miner donor clone of area080_prog + prune

#ifndef RECOVERED_AREA081_PROG_CPP
#define RECOVERED_AREA081_PROG_CPP

// Sibling clone of area080_prog (0x3ca820) onto area081_prog (0x36c210) by tools/siblings.py.
// Calls, globals and immediates were mapped from the aligned retail code;
// check the substitutions (README.md) before trusting names.

// Recovered from area080.cpp: area081_prog at 0x3ca820, 360 bytes.
// init plus area070 item_sub trio

// Recovered from area080.cpp: area081_prog at 0x3ca820, 360 bytes.
// area081_prog. A zero update runs area081_init and then takes items 24, 27
// and 28 from the player's stock (same calls as area070_init); otherwise it
// runs area081_main and the torch sound controller.

#ifndef RECOVERED_AREA080_PROG_CPP
#define RECOVERED_AREA080_PROG_CPP

class classSCENARIO;
class classAREA;

extern classSCENARIO DAT_00551c00;
extern unsigned short DAT_004be338;

extern "C" unsigned char item_sub(classSCENARIO *, unsigned char, unsigned int, unsigned char);
void area081_init(classAREA *pArea, int torch);
void area081_main(classAREA *pArea);
void Torch_SE_Controler_080(int torch);

// The player character kind is bits 4..7 of the save word.
static inline bool pl_kind_is_main(void)
{
    return ((DAT_004be338 >> 4) & 0xf) == 0 || ((DAT_004be338 >> 4) & 0xf) == 3;
}

// The item level is 0 for the two main characters, 1 for kind 1 and 2 otherwise.
static inline unsigned char pl_item_lv(void)
{
    return pl_kind_is_main() ? (unsigned char)0
                             : (((DAT_004be338 >> 4) & 0xf) == 1 ? (unsigned char)1
                                                                 : (unsigned char)2);
}

void area081_prog(classAREA *pArea, int rno)
{
    if (rno == 0) {
        area081_init(pArea, rno);
        item_sub(&DAT_00551c00, pl_item_lv(), 24, 1);
        item_sub(&DAT_00551c00, pl_item_lv(), 27, 3);
        item_sub(&DAT_00551c00, pl_item_lv(), 28, 1);
    } else {
        area081_main(pArea);
    }
}

#endif

#endif
