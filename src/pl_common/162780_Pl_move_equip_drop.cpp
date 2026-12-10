// Pl_move_equip_drop  0x162780  (184 B)  from pl_common.cpp
// State 0 clears m624, copies mRno3 to m621 (drop masks 0x7f) and
// clears m6cc, then advances; state 1 calls Com_attack_equip_drop and,
// on success, either stores m690 in m14 (drop, bit 7 set) or calls
// Pl_wait_param_set(p,0), returning 1.  The bit-7 branch must keep the Pl_wait_param_set call in the fall-through: writing if (bit) store; else call; inverts the test and is 16 words off.  Verified byte-exact.

#include "include/recovered_types.h"
extern unsigned int g_player_motion_flags;
extern "C" int Com_attack_equip_drop(classCHARACTER*);
extern "C" int Com_attack_equip_exchange(classCHARACTER*);
extern "C" void Pl_wait_param_set(classPLAYER*, int);
unsigned int Pl_move_equip_drop(classPLAYER* pPl)
{
  unsigned int result = 0;
  char *q = (char*)pPl;
  g_player_motion_flags = 0;
  switch (pPl->mRno2) {
  default: goto done;
  case 0:
    q[0x624] = 0;
    q[0x621] = ((unsigned char *)q)[0x17] & 0x7f;
    *(int*)(q + 0x6cc) = 0;
    ++pPl->mRno2;
  case 1:
    if (Com_attack_equip_drop(pPl)) {
      if (!(((unsigned char *)q)[0x17] & 0x80))
        Pl_wait_param_set(pPl, 0);
      else
        *(int*)(q + 0x14) = *(int*)(q + 0x690);
      result = 1;
    }
    break;
  }
done:
  return result;
}
