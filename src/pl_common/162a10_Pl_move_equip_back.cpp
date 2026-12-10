#include "include/recovered_types.h"
extern unsigned int g_player_motion_flags;
extern "C" int Com_attack_equip_back(classCHARACTER*);
unsigned int Pl_move_equip_back(classPLAYER* pPl)
{
  int input_state;
  unsigned int result = 0;
  g_player_motion_flags = 0;
  switch (pPl->mRno2) {
  default: goto check_input;
  case 0:
    pPl->mCom_attack_rno0 = 0;
    pPl->mCom_attack_type = pPl->mRno3;
    pPl->mAttack_ctrl_flag = 0;
    ++pPl->mRno2;
  case 1:
    if (Com_attack_equip_back(pPl)) {
      *reinterpret_cast<unsigned int*>(&pPl->mRno0) = *reinterpret_cast<unsigned int*>(&pPl->mRno0_rsv);
      result = 1;
    }
    break;
  }
check_input:
  // The weapon pointer is declared first to match the retail register allocation.
  classWEAPON* weapon = pPl->mpWeapon[1];
  unsigned int on = pPl->mPad_custom.On;

  if ((on & 0x10000) == 0) goto inactive;
  if ((pPl->mAttribute & 0xc0) != 0) goto check_weapon;
  input_state = 1;
  goto have_state;
check_weapon:
  if ((on & 0x400000) == 0) goto active;
  if (weapon == 0) goto secondary;
  if ((weapon->mWep_equip_flag & 0x800000000000UL) == 0) goto secondary;
active:
  input_state = 1;
  goto have_state;
secondary:
  input_state = 2;
  goto have_state;
inactive:
  input_state = 0;
have_state:
  if (input_state != 0)
    pPl->mCondition |= 0x4000000UL;
  return result;
}
