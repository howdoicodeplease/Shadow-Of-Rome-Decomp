extern unsigned char g_addr_46fa70[];
extern unsigned char g_addr_55f830[];
extern "C" void retail_area073_main__FP9classAREA(void*);
extern "C" void retail_area_init__14classCOLOSSEUMFP14COLOSSEUM_INFOi(void*, void*, int);

class classAREA;
void area073_prog(classAREA* pArea, int rno)
{

  if (rno == 0) {
    *(unsigned char *)(((char*)pArea + 0x3b)) = 1;
    retail_area_init__14classCOLOSSEUMFP14COLOSSEUM_INFOi((void*)((void*)(void*)g_addr_55f830), (void*)((unsigned int*)(unsigned int*)g_addr_46fa70), (int)(1));
    *(unsigned char *)pArea = 0;
  }
  else {
    retail_area073_main__FP9classAREA((void*)(pArea));
  }
  return;

}
