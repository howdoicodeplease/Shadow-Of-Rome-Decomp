#ifndef RECOVERED_C_SHOP_DATA_INIT_CPP
#define RECOVERED_C_SHOP_DATA_INIT_CPP

#include "include/recovered_types.h"

// Recovered from c_shop.cpp: data_init at 0x30b970, 16 bytes, linkage data_init__9classSHOPFv, return void.
//
// Retail code: 3 store(s) through the object or
// a derived base (sw 68; sw 72; sw 0) ending in jr ra.
// Member names come from the DWARF record for classSHOP,
// resolved through its base-class chain.

void classSHOP::data_init()
{
    mpShop_data = 0;
    mpShop_tex_handle = 0;
    mpAnm_spr = 0;
}

#endif
