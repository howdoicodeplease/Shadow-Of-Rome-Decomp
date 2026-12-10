#ifndef RECOVERED_C_FADE_TASK_FADE_CHECK_CPP
#define RECOVERED_C_FADE_TASK_FADE_CHECK_CPP

// Recovered from c_fade_task.cpp: classFADE_TASK::fade_check at 0x21e8e0,
// 104 bytes.  Returns 0 unless the fade system at 0x4bd720 answers the
// query with mode 3, the task's m8 bit 0 is set, and then returns
// (m8 & 2) ? 0 : 1 (the branchless sltu/xori/andi trio).
//
// Both guards are early returns (`== 0` and `!(m8 & 1)`) so the false paths
// share the `move v0,zero` exits; the positive `if (m8 & 1)` form inverts
// the branch and moves the sltu/xori trio into the delay path.

class classFADE_TASK {
public:
    char pad0[8];
    unsigned int m8;

    unsigned int fade_check();
};

extern unsigned char DAT_004bd720[];
extern "C" int ext_0012e0e0(int, int);

unsigned int classFADE_TASK::fade_check()
{
    if (ext_0012e0e0((int)DAT_004bd720, 3) == 0)
        return 0;
    if (!(m8 & 1))
        return 0;
    return (m8 & 2) ? 0 : 1;
}

#endif
