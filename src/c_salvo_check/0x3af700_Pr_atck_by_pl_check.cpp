class classEMNPC_CORE;
int Pr_atck_by_pl_check(classEMNPC_CORE* pEm, unsigned long cond, int die_flag)
{
  if ((*(unsigned long *)(((char*)pEm + 0x30)) & cond) != 0 &&
      (3 >= *(unsigned char *)(((char*)pEm + 0x450)) &&
       *(int *)(((char*)pEm + 0x47c)) != 0 &&
       (die_flag == -1 || *(char *)(((char*)pEm + 0x77c)) == die_flag))) {
    return 1;
  }
  return 0;
}
