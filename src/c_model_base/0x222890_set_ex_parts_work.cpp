class MD_PARTS_WORK;
class MD_EX_PARTS_WORK;
void set_ex_parts_work(MD_PARTS_WORK* pParts, MD_EX_PARTS_WORK* pMem, unsigned int id)
{
  int iVar1;
  int *piVar2;
  piVar2 = (int*)((int *)(((char*)pParts + 0x20)));
  for (iVar1 = *(int *)(((char*)pParts + 0x20)); iVar1 != 0; iVar1 = *(int *)(iVar1 + 4)) {
    piVar2 = (int*)((int *)(iVar1 + 4));
  }
  *piVar2 = (int)pMem;
  *(unsigned int *)*piVar2 = id;
  *(unsigned int *)(*piVar2 + 4) = 0;
  return;
}
