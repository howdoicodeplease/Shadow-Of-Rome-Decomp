// Recovered from om0a.cpp: om0a_move at 0x295b40, 112 bytes.
// EE quadword copy through include/vu0.h sceVu0CopyVector

#ifndef RECOVERED_OM0A_MOVE_CPP
#define RECOVERED_OM0A_MOVE_CPP

#include "include/vu0.h"
struct JNT { char pad[48]; sceVu0FVECTOR pos; };
struct STATE { char pad[48]; unsigned long flag; };
struct OWNER { char pad[208]; STATE* pState; };
class classOM {
public:
    char pad[144]; sceVu0FVECTOR pos; char pad2[178-160]; short dir; char pad3[224-180]; JNT* pJnt;
    char pad4[1216-228]; int timer; char pad5[1294-1220]; short dir_old; char pad6[1900-1296]; OWNER* pOwner;
};
void Om0a_jnt_calc(classOM* pOm);
void om0a_move(classOM* pOm)
{
    OWNER* pOwner = pOm->pOwner;
    sceVu0CopyVector(pOm->pJnt->pos, pOm->pos);
    if ((pOwner->pState->flag & 8) == 0) {
        Om0a_jnt_calc(pOm);
    } else {
        pOm->timer = 0;
    }
    pOm->dir_old = pOm->dir;
}

#endif
