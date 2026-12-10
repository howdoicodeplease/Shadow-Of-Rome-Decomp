// Recovered from c_adj_scr_man.cpp: add_poly_attr_set at 0x1457e0, 208 bytes.
// group1 clean C

#ifndef RECOVERED_ADD_POLY_ATTR_SET_CPP
#define RECOVERED_ADD_POLY_ATTR_SET_CPP

// Recovered from c_adj_scr_man.cpp: add_poly_attr_set at 0x1457e0, 208 bytes.
// Polygon collision attribute from the type byte: the low nibble picks the
// surface kind, the high bits add flags.

struct ADJ_SCR_PRIM_POLY3 {
    unsigned char _pad_0[0x28];
    unsigned int mAttr;            // +0x28
};

void add_poly_attr_set(ADJ_SCR_PRIM_POLY3 *pPrim, int type)
{
    switch (type & 0xf) {
    case 1:
        pPrim->mAttr = 0x100;
        break;
    case 2:
        pPrim->mAttr = 0x200;
        break;
    case 3:
        pPrim->mAttr = 0x2000;
        break;
    default:
        pPrim->mAttr = 0;
        break;
    }
    if (type & 0x80) {
        pPrim->mAttr |= 0x20;
    }
    if (type & 0x40) {
        pPrim->mAttr |= 0x10;
    }
    if (type & 0x20) {
        pPrim->mAttr |= 2;
    }
    if (type & 0x10) {
        pPrim->mAttr |= 8;
    }
}

#endif
