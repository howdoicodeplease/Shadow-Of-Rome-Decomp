// Recovered declarations for the classCTRL inheritance chain, from the legacy
// DWARF 1 records in SLES_529.50 (SHA-256 7d6133258ae1c5bc16ea5db98b8860045da34fcbefc5211648ad8c56525d9f10).
//
// Evidence:
//   classCTRL       record 0x12598cd, recorded size 1072
//   classOBJ_MODEL  record 0x125a512, recorded size 896, base classWORK_CORE at 0
//   classWORK_CORE  record 0x1259466, recorded size 64  (see class_work_core.h)
//
// CodeWarrior records a base subobject as a nameless child of tag 0x1C with a
// type reference and a location; decomp/tools/type_layout.py reports these
// under "base_classes". classCTRL carries such a record pointing at
// classOBJ_MODEL with byte offset 0, and classOBJ_MODEL likewise carries one
// pointing at classWORK_CORE with byte offset 0. The first named member of
// classCTRL is mpParent at offset 896, which is exactly where classOBJ_MODEL's
// recorded 896 bytes end, so the chain occupies bytes 0..895 in order.
//
// PARTIAL DECLARATIONS. classOBJ_MODEL's 47 remaining members (mpLoad_model
// at 64 through mGnd_manage_timer at 882, needing classMODEL at 448 bytes and
// classADJ_OBJ at 128 bytes) and classCTRL's seven members (mpParent at 896
// through mFree at 944) are not yet reconstructed, so these two classes do
// not yet reach their recorded sizes of 896 and 1072. They are declared only
// as far as the currently matched function needs, which is the inherited
// classWORK_CORE bytes. Extend them, and assert the recorded sizes in
// decomp/src/layout_checks.cpp, before matching any function that touches a
// later member.
//
// Access control is not recorded in DWARF 1; the members are declared public
// so the recovered out-of-line definitions can reach them.

#include "class_work_core.h"

class classOBJ_MODEL : public classWORK_CORE {
public:
    // 47 members not yet recovered; recorded size 896.
};

class classCTRL : public classOBJ_MODEL {
public:
    // mpParent (classOBJ_MODEL *) at 896, mHit at 900, mLockon at 912,
    // mpProg_adr at 924, mpQuit_prog_adr at 928, mpFree at 932 and mFree at
    // 944 are not yet recovered; recorded size 1072.
};
