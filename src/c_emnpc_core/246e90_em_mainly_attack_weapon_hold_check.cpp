class classEMNPC_CORE {
public:
    int em_mainly_attack_weapon_hold_check(classEMNPC_CORE* pEm);
};

int classEMNPC_CORE::em_mainly_attack_weapon_hold_check(classEMNPC_CORE* pEm)
{
    unsigned int* self = (unsigned int*)this;

  unsigned int uVar1;
  
  uVar1 = 0;
  if ((*(int *)(((char*)pEm + 0x51c)) != 0) &&
     ((*(unsigned long *)(*(int *)(((char*)pEm + 0x51c)) + 0x4e8) & 0x1000000) != 0)) {
    uVar1 = uVar1 | 1;
  }
  if ((*(int *)(((char*)pEm + 0x524)) != 0) &&
     ((*(unsigned long *)(*(int *)(((char*)pEm + 0x524)) + 0x4e8) & 0x1000000) != 0)) {
    uVar1 = uVar1 | 4;
  }
  if ((*(int *)(((char*)pEm + 0x520)) != 0) &&
     ((*(unsigned long *)(*(int *)(((char*)pEm + 0x520)) + 0x4e8) & 0x1000000) != 0)) {
    uVar1 = uVar1 | 2;
  }
  if ((*(int *)(((char*)pEm + 0x528)) != 0) &&
     ((*(unsigned long *)(*(int *)(((char*)pEm + 0x528)) + 0x4e8) & 0x1000000) != 0)) {
    uVar1 = uVar1 | 8;
  }
  return uVar1;

}
