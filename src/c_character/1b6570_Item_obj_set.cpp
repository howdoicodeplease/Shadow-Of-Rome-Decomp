// Recovered from c_character.cpp: Item_obj_set at 0x1b6570, 216 bytes.

// Recovered from c_character.cpp: Item_obj_set at 0x1b6570, 216 bytes.
// Creates the object model for an item: looks up its OM id (70 and 255 both
// use model 70), allocates it from the work manager, then stores the item id,
// a set flag, the position and the yaw.

#ifndef RECOVERED_ITEM_OBJ_SET_CPP
#define RECOVERED_ITEM_OBJ_SET_CPP

#include "include/vu0.h"

class classOBJ_MODEL;

class classOM {
public:
    unsigned char _pad_0[0x390];
    sceVu0FVECTOR mPos;         // +0x390
    unsigned char _pad_3a0[2];
    short mDir_y;               // +0x3a2
    unsigned char _pad_3a4[0x696 - 0x3a4];
    unsigned char mItem_id;     // +0x696
    unsigned char mItem_set;    // +0x697
};

class classWORK_MAN {
public:
    classOBJ_MODEL *malloc(unsigned int, unsigned int, unsigned int, unsigned int);
};

extern unsigned char DAT_00436470[];
extern classWORK_MAN Work_man;

classOBJ_MODEL *Item_obj_set(unsigned int item_id, float *pos, int dir_y)
{
    classOM *pOm;
    int om_id;

    om_id = DAT_00436470[item_id];
    switch (om_id) {
    case 255:
    case 70:
        pOm = (classOM *)Work_man.malloc(8, 70, 0, 0);
        break;
    default:
        pOm = (classOM *)Work_man.malloc(8, om_id, 0, 0);
        break;
    }
    if (pOm != 0) {
        pOm->mItem_id = item_id;
        pOm->mItem_set = 1;
        sceVu0CopyVector(pOm->mPos, pos);
        pOm->mDir_y = dir_y;
    }
    return (classOBJ_MODEL *)pOm;
}

#endif
