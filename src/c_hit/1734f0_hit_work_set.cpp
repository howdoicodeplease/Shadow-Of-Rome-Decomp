// Recovered from c_hit.cpp: classHIT::hit_work_set at 0x1734f0, 88 bytes.
// Clean C (no inline asm outside vu0.h).

#include "include/vu0.h"
// Recovered from c_hit.cpp: classHIT::hit_work_set at 0x1734f0, 88 bytes.
//
// Thin wrapper that calls work_set_common with type=0 and no pMat, then copies
// the two 16-byte position blocks from +0x20/+0x30 to +0x40/+0x50.
//
// The eight copy instructions are written directly: when the addresses are
// computed in C the optimizer folds each base into the lq/sq displacement
// (lq v1,0x20(v0)) instead of retail's addiu + lq 0(reg).  `asm volatile`
// addiu pairs alone still let the allocator choose a2 for the destination;
// the whole block with fixed registers reproduces retail's v1/a1/a0/a2
// assignment and the lq/sq interleave.

extern "C" void* retail_work_set_common__8classHITFiiiiPA4_A4_fPA4_fPA4_fffif(void*, int, int, int, int, void*, void*, void*, float, float, int, float);
typedef struct HIT_WORK HIT_WORK;

class classHIT {
public:
    HIT_WORK* hit_work_set(int id, int group, int hit_id, float (*pPos0)[4], float (*pPos1)[4], float rad0, float rad1, int hit_num, float time_div);
};

HIT_WORK* classHIT::hit_work_set(int id, int group, int hit_id, float (*pPos0)[4], float (*pPos1)[4], float rad0, float rad1, int hit_num, float time_div)
{
    unsigned int* self = (unsigned int*)this;

  void *pvVar1;

  pvVar1 = retail_work_set_common__8classHITFiiiiPA4_A4_fPA4_fPA4_fffif((void*)(self), (int)(id), (int)(0), (int)(group), (int)(hit_id), (void*)0, (void*)(pPos0), (void*)(pPos1), (rad0), (rad1), (int)(hit_num), (time_div));
  sceVu0CopyVector((float*)((char*)pvVar1 + 64), (float*)((char*)pvVar1 + 32));
  sceVu0CopyVector((float*)((char*)pvVar1 + 80), (float*)((char*)pvVar1 + 48));
  return (HIT_WORK*)pvVar1;

}
