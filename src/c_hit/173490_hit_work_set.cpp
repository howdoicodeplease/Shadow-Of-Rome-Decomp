// Recovered from c_hit.cpp: classHIT::hit_work_set at 0x173490, 96 bytes.
// Clean C (no inline asm outside vu0.h).

#include "include/vu0.h"
// Recovered from c_hit.cpp: classHIT::hit_work_set at 0x173490, 96 bytes.
//
// Same wrapper as 0x1734f0 with type=1 and a matrix passed through to
// work_set_common.  The post-call 16-byte copy uses the same fixed-register
// asm block; C-level copies get folded into lq/sq displacements.

extern "C" void* retail_work_set_common__8classHITFiiiiPA4_A4_fPA4_fPA4_fffif(void*, int, int, int, int, void*, void*, void*, float, float, int, float);
typedef struct HIT_WORK HIT_WORK;

class classHIT {
public:
    HIT_WORK* hit_work_set(int id, int group, int hit_id, float (*pMat)[4][4], float (*pOfs0)[4], float (*pOfs1)[4], float rad0, float rad1, int hit_num, float time_div);
};

HIT_WORK* classHIT::hit_work_set(int id, int group, int hit_id, float (*pMat)[4][4], float (*pOfs0)[4], float (*pOfs1)[4], float rad0, float rad1, int hit_num, float time_div)
{
    unsigned int* self = (unsigned int*)this;

  void *pvVar1;

  pvVar1 = retail_work_set_common__8classHITFiiiiPA4_A4_fPA4_fPA4_fffif((void*)(self), (int)(id), (int)(1), (int)(group), (int)(hit_id), (void*)(pMat), (void*)(pOfs0), (void*)(pOfs1), (rad0), (rad1), (int)(hit_num), (time_div));
  sceVu0CopyVector((float*)((char*)pvVar1 + 64), (float*)((char*)pvVar1 + 32));
  sceVu0CopyVector((float*)((char*)pvVar1 + 80), (float*)((char*)pvVar1 + 48));
  return (HIT_WORK*)pvVar1;

}
