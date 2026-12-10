// Recovered subset of the retail translation unit c_print.cpp
// (compilation unit record 0x73152, producer "MW MIPS C Compiler").
//
// set_draw_page: subprogram record 0x731a6, DWARF PC range 0x13d0c0..0x13d0c8
// (8 bytes), line row for source line 83, return type void, parameter
// "page" of type unsigned char, linkage name set_draw_page__10classPRINTFUc.
//
// Retail code at 0x13d0c0:
//   13d0c0: 03e00008  jr   ra
//   13d0c4: a0851029  sb   a1,4137(a0)
//
// a0 holds this, a1 holds page, and the byte store to mMoji.Set_page_no
// (classPRINT offset 4137) sits in the return delay slot.

#include "include/class_print.h"

void classPRINT::set_draw_page(unsigned char page)
{
    mMoji.Set_page_no = page;
}
