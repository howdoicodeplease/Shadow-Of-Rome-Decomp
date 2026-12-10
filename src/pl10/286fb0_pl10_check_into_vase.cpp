// pl10_check_into_vase  0x286fb0  (112 B)  from pl10.cpp
// Reads mAct_atr_param (+0x588) -> +0x10 -> mLife (+0x382).  If life is
// non-positive, Pl_wait_param_set(p,0) and return 1.  Otherwise Pl_search_ck;
// on success sets the Rno word at +0x14 to 0x2100 + mRno0 (mRno1=0x21) and
// returns 1, else 0.  Verified byte-exact.

#include "include/recovered_types.h"

extern "C" void Pl_damage_result_check_sub(classPLAYER *, int);
extern "C" int Pl_search_ck(classPLAYER *);
extern "C" void Pl_wait_param_set(classPLAYER *, int);

unsigned int pl10_check_into_vase(classPLAYER *p)
{
    void *act = *(void **)((char *)p + 0x588);
    void *obj = *(void **)((char *)act + 0x10);
    if (*(short *)((char *)obj + 0x382) <= 0) {
        Pl_wait_param_set(p, 0);
        return 1;
    }
    if (Pl_search_ck(p) != 0) {
        *(int *)((char *)p + 0x14) = p->mRno0 + 0x2100;
        return 1;
    }
    return 0;
}
