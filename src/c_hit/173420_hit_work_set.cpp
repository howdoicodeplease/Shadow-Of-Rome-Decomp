// Recovered from c_hit.cpp: classHIT::hit_work_set at 0x173420, 112 bytes.
// Clean C (no inline asm outside vu0.h).

#include "include/vu0.h"
// Recovered from c_hit.cpp: classHIT::hit_work_set at 0x173420, 112 bytes.
//
// The four pointer arguments split: pPos0/pPos1 go to work_set_common, while
// pOld0/pOld1 are copied into the new work record at +0x40/+0x50 after the
// call.  pOld0/pOld1 must be asm inputs so the allocator keeps them in s1/s0
// across the call; the copy itself is a fixed-register block because C-level
// copies fold both destination displacements into the sq instructions.

extern "C" void* retail_work_set_common__8classHITFiiiiPA4_A4_fPA4_fPA4_fffif(void*, int, int, int, int, void*, void*, void*, float, float, int, float);
typedef struct HIT_WORK HIT_WORK;

class classHIT {
public:
    HIT_WORK* hit_work_set(int id, int group, int hit_id, float (*pPos0)[4], float (*pPos1)[4], float (*pOld0)[4], float (*pOld1)[4], float rad0, float rad1, int hit_num, float time_div);
};

HIT_WORK* classHIT::hit_work_set(int id, int group, int hit_id, float (*pPos0)[4], float (*pPos1)[4], float (*pOld0)[4], float (*pOld1)[4], float rad0, float rad1, int hit_num, float time_div)
{
    unsigned int* self = (unsigned int*)this;

  void *pvVar1;

  pvVar1 = retail_work_set_common__8classHITFiiiiPA4_A4_fPA4_fPA4_fffif((void*)(self), (int)(id), (int)(0), (int)(group), (int)(hit_id), (void*)0, (void*)(pPos0), (void*)(pPos1), (rad0), (rad1), (int)(hit_num), (time_div));
  sceVu0CopyVector((float*)((char*)pvVar1 + 64), *pOld0);
  sceVu0CopyVector((float*)((char*)pvVar1 + 80), *pOld1);
  return (HIT_WORK*)pvVar1;

}
