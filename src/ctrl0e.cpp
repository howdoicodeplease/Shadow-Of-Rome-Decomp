// Recovered subset of the retail translation unit ctrl0e.cpp
// (producer "MW MIPS C Compiler").
//
// ctrl0e_move_init: DWARF PC range 0x3331d0..0x3331e4 (20 bytes), line rows
// for source lines 76 and 77, return type void, single parameter pCtrl of
// type classCTRL *, linkage name ctrl0e_move_init__FP9classCTRL.
//
// Retail code at 0x3331d0:
//   3331d0: 24030001  li   v1,1
//   3331d4: a0830015  sb   v1,21(a0)
//   3331d8: a0800016  sb   zero,22(a0)
//   3331dc: 03e00008  jr   ra
//   3331e0: a0800017  sb   zero,23(a0)
//
// a0 holds pCtrl. Offsets 21, 22 and 23 are mRno1, mRno2 and mRno3 of the
// inherited classWORK_CORE base (resolved through the two tag 0x1C base
// records of classCTRL and classOBJ_MODEL).

#include "include/class_ctrl.h"

void ctrl0e_move_init(classCTRL* pCtrl)
{
    pCtrl->mRno1 = 1;
    pCtrl->mRno2 = 0;
    pCtrl->mRno3 = 0;
}
