class classOM;
int Pr_atck_om_by_pl_check(classOM* pOm, unsigned long cond)
{
  if ((*(unsigned long *)(((char*)pOm + 0x30)) & cond) != 0) {
    if (*(int *)(((char*)pOm + 0x47c)) != 0) {
      return 1;
    }
  }
  return 0;
}
