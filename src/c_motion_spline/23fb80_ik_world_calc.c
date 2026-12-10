// Clean C (no inline asm outside vu0.h).

#include "include/vu0.h"

struct IK_INFO
{
  unsigned char _pad_0[112];
};
struct IK_WORK
{
  unsigned char _pad_0[0xe0];
  unsigned int mE0;
  unsigned char _pad_e4[0x100 - 0xe4];
};
struct SPLINE_MOTION_WORK
{
  unsigned char _pad_0[0x2c0];
  struct IK_WORK *m2c0;
  unsigned char _pad_2c4[0x2dc - 0x2c4];
  unsigned int m2dc;
  unsigned char _pad_2e0[0x330 - 0x2e0];
};
struct classMOTION_SPLINE
{
  unsigned char _pad_0[0xc0];
  sceVu0FMATRIX mC0;
  sceVu0FMATRIX m100;
  unsigned char _pad_140[0x1d0 - 0x140];
  struct SPLINE_MOTION_WORK *m1d0;
  struct IK_INFO *m1d4;
  unsigned char _pad_1d8[0x1f4 - 0x1d8];
  unsigned char m1f4;
  unsigned char m1f5;
  unsigned char m1f6;
};
extern unsigned int DAT_004b0d70[] __attribute__((section(".sdata")));
extern void ik_world_calc_sub(void *, struct IK_INFO *, struct IK_WORK *, void *);
void ik_world_calc__18classMOTION_SPLINEFv(struct classMOTION_SPLINE *this)
{
  unsigned char *new_var;
  struct SPLINE_MOTION_WORK *pSmw;
  struct classMOTION_SPLINE *new_var2;
  unsigned int i;
  for (i = 0; i < this->m1f4; i++)
  {
    pSmw = &this->m1d0[i];
    if (!(pSmw->m2dc & 8))
    {
      continue;
    }
    new_var = ((unsigned char *) this) + ((pSmw->m2dc & 1) << 6);
    {
      unsigned char *dst = ((unsigned char *) DAT_004b0d70[(pSmw->m2dc & 2) >> 1]) + (((unsigned int) this->m1f6) << 6);
      unsigned char *src = new_var - (-0xc0);
      sceVu0CopyMatrix((float (*)[4])dst, (const float (*)[4])src);
    }
    {
      unsigned int j;
      for (j = 0; j < this->m1f5; j++)
      {
        struct IK_WORK *pWork;
        if (!((pSmw->m2c0 + j)->mE0 & 1))
        {
          continue;
        }
        new_var2 = this;
        ik_world_calc_sub(this, &new_var2->m1d4[j], pSmw->m2c0 + j, (void *) DAT_004b0d70[(pSmw->m2dc & 2) >> 1]);
      }

    }
  }

}
