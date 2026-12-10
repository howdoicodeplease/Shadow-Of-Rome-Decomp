class classADJ_SCR_MAN;
int Adj_scr_man_check_cnt_get(classADJ_SCR_MAN* pMan)
{
  if (*(int *)(((char*)pMan + 0x48)) == 0) {
    return *(int *)(((char*)pMan + 0x44));
  }
  if (*(int *)(((char*)pMan + 0x4c)) != 0) {
    return *(int *)(*(int *)(((char*)pMan + 0x4c)) + 0x44);
  }
  return 0;
}
