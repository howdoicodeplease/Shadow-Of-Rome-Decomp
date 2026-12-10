// Recovered subset of the retail translation unit c_adj_scr_man.cpp
// (compilation unit record 0xe78e1, producer "MW MIPS C Compiler").
//
// model_valid_check: subprogram record 0xe793b, DWARF PC range
// 0x145f00..0x145f0c (12 bytes), line rows for source lines 377..380,
// return type signed integer, no recorded parameters besides "this",
// linkage name model_valid_check__16classADJ_SCR_MANFv.
//
// Retail code at 0x145f00:
//   145f00: 8c820058  lw   v0,88(a0)
//   145f04: 03e00008  jr   ra
//   145f08: 0002102b  sltu v0,zero,v0
//
// a0 holds this; the loaded word is mpModel_work_tag (offset 88) and the
// unsigned "less than zero" sets the int result to 1 exactly when the
// pointer is non-null.

#include "include/class_adj_scr_man.h"

int classADJ_SCR_MAN::model_valid_check()
{
    return mpModel_work_tag != 0;
}
