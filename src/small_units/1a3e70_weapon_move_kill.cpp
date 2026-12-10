// weapon_move_kill  0x1a3e70  (116 B)  from weapon.cpp
// Clears mWork_status bit 1; releases mpParent via release_set unless it is
// the weapon itself; clears mWep_blur_status and mpParent; resets the model
// joints; sets the Rno word at +0x14 to 2 and ORs bit 32 of mCondition2.
// The raw word store is required (separate byte stores do not merge).
// Verified byte-exact.

#include "include/recovered_types.h"

extern "C" void release_set__11classWEAPONFP14classOBJ_MODELUc(classWEAPON *, classOBJ_MODEL *, unsigned char);
extern "C" void jnt_parent_reset_all__15classMODEL_BASEFv(void *);

extern "C" void weapon_move_kill__11classWEAPONFv(classWEAPON *w)
{
    w->mWork_status &= 0xfffd;
    if (w->mpParent) {
        if (w->mpParent != (classOBJ_MODEL *)w)
            release_set__11classWEAPONFP14classOBJ_MODELUc(w, w->mpParent, 0);
        w->mWep_blur_status = 0;
        w->mpParent = 0;
    }
    jnt_parent_reset_all__15classMODEL_BASEFv(&w->mModel);
    *(int *)((char *)w + 0x14) = 2;
    w->mCondition2 |= 0x400000000ULL;
}
