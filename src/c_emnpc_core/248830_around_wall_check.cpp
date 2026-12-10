// Recovered from c_emnpc_core.cpp: around_wall_check at 0x248830, 96 bytes.
// EE quadword copy through include/vu0.h sceVu0CopyVector

#ifndef RECOVERED_AROUND_WALL_CHECK_CPP
#define RECOVERED_AROUND_WALL_CHECK_CPP

#include "include/vu0.h"
struct JNT { char pad[48]; sceVu0FVECTOR pos; };
class classEMNPC_CORE {
public:
    char pad[144]; sceVu0FVECTOR pos; char pad2[178-160]; short dir; char pad3[224-180]; JNT* pJnt;
    int around_wall_check(int jnt_no, float r, int flag);
    int around_wall_check_main(float* pos, int dir, float r, int flag);
};
int classEMNPC_CORE::around_wall_check(int jnt_no, float r, int flag)
{
    sceVu0FVECTOR wpos;
    if (jnt_no == -1) {
        sceVu0CopyVector(wpos, pos);
    } else {
        sceVu0CopyVector(wpos, pJnt[jnt_no].pos);
    }
    return around_wall_check_main(wpos, dir, r, flag);
}

#endif
