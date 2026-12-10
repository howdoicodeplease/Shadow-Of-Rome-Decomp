// Compile-only layout checks: the recovered declarations must reproduce the
// class sizes recorded in the retail DWARF 1 data.
//
//   classPRINT          4176   (record 0x6e667)
//   PRINT_WK            4160   (record 0x6e6d5)
//   classADJ_SCR_MAN     112   (record 0xd9cb4)
//   classWORK_CORE        64   (record 0x1259466)
//
// Build with: mwccps2.exe -c -O3 -I<src-dir> -o checks.o layout_checks.cpp
// A wrong size turns the check into a zero-length array and fails the
// compilation, so a successful compile is the assertion.
//
// Member offsets are not checked here because this compiler archive ships no
// standard headers (offsetof is unavailable). They are proven directly by the
// matched retail instructions instead: 4137 in set_draw_page (sb a1,4137(a0))
// and 88 in model_valid_check (lw v0,88(a0)).

#include "include/class_print.h"
#include "include/class_adj_scr_man.h"
#include "include/class_ctrl.h"

typedef char check_classPRINT_size[sizeof(classPRINT) == 4176];
typedef char check_PRINT_WK_size[sizeof(PRINT_WK) == 4160];
typedef char check_classADJ_SCR_MAN_size[sizeof(classADJ_SCR_MAN) == 112];
typedef char check_classWORK_CORE_size[sizeof(classWORK_CORE) == 64];
