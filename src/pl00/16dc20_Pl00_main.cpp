// Pl00_main  0x16dc20  (168 B)  from pl00.cpp
// Three-table dispatcher: if mRno2 != 0 call g_main_tbl1[mRno1](p); always
// call g_main_tbl2[mRno1](p); when mAttack_ctrl_flag & 3, OR 0x40000000
// into the u64 at +0x20 and call g_main_tbl3[mAttack_rno0](p).  The tables
// are at 0x429130/0x429250/0x429370.  Verified byte-exact.

#include "include/recovered_types.h"
typedef void (*MAIN_FN)(classPLAYER *);
extern MAIN_FN g_main_tbl1[];
extern MAIN_FN g_main_tbl2[];
extern MAIN_FN g_main_tbl3[];

void Pl00_main(classPLAYER *p)
{
    if (p->mRno2 != 0)
        g_main_tbl1[p->mRno1](p);
    g_main_tbl2[p->mRno1](p);
    if (p->mAttack_ctrl_flag & 3) {
        *(unsigned long long *)((char *)p + 0x20) |= 0x40000000;
        g_main_tbl3[p->mAttack_rno0](p);
    }
}
