#include "include/recovered_types.h"

extern unsigned char fn333070[];
extern unsigned char fn332f60[];
extern unsigned char fn332f70[];

void Em36_init(classEMNPC_CORE* pEm)
{
    pEm->mpMove_func_adr = (void*)fn333070;
    pEm->mpDamage_func_adr = (void*)fn332f60;
    pEm->mpDamage_set_func_adr = (void*)fn332f70;
    pEm->mCtrl_attr |= 1;
    pEm->mMuteki_flag = 0xff;
    pEm->mLife_max = 0xffff;
    pEm->mLife = 0xffff;
    pEm->mMap_color = 0;
    pEm->mRno1 = 1;
    pEm->mRno2 = 0;
    pEm->mRno3 = 0;
}
