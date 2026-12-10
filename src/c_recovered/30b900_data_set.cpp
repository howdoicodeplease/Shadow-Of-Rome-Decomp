extern "C" int retail_malloc__9classHEAPFUii(void*, int, int);
extern "C" int retail_anm_data_set__12classANM_SPRFPv(void*, void*);
extern "C" int retail_init__12classANM_SPRFv(void*);
extern unsigned char DAT_004bd6c0;

class classSHOP {
public:
    void data_set(void* pPtr);
};

void classSHOP::data_set(void* pPtr)
{
  unsigned int uVar1;
  
  uVar1 = retail_malloc__9classHEAPFUii((void*)(&DAT_004bd6c0), (int)(0xfac), (int)(0x10));
  *(unsigned int *)this = uVar1;
  if (*(void **)this != (void *)0x0) {
    retail_init__12classANM_SPRFv((void*)(*(void **)this));
    retail_anm_data_set__12classANM_SPRFPv((void*)(*(void **)this), (void*)(pPtr));
  }
  return;

}
