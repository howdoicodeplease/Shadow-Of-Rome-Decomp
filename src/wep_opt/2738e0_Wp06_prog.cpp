extern "C" void* retail_Set_all_tbl_efc_pos__FUsUiPf(int, int, void*);

class classWEAPON;
void Wp06_prog(classWEAPON* pWep)
{

  if ((*(char *)(((char*)pWep + 0x397)) == '\t') && (*(char *)(((char*)pWep + 0x398)) != '\t')) {
    retail_Set_all_tbl_efc_pos__FUsUiPf((int)(0x25), (int)(0x400), (void*)((void *)(*(int *)(((char*)pWep + 0xe0)) + 0x30)));
  }
  return;

}
