extern "C" void retail_se_call__FUiUiPfUiScUc(int, int, void*, int, int, int);

class classAREA;
void area063_prog(classAREA* pArea, int rno)
{

  if (rno == 0) {
    *(unsigned char *)(((char*)pArea + 0x3b)) = 1;
    retail_se_call__FUiUiPfUiScUc((int)(0x200c00), (int)(0x630), (void*)0, (int)(0), (int)(0), (int)(0));
  }
  return;

}
