extern "C" void retail_status_set__11classWEAPONFi(void*, int);

class classCHARACTER {
public:
    void weapon_release_check();
};

void classCHARACTER::weapon_release_check()
{
    unsigned int* self = (unsigned int*)this;

  void *pvVar1;
  
  pvVar1 = *(void **)(((char*)self + 0x51c));
  if ((pvVar1 != (void *)0x0) && ((*(unsigned long *)(((char*)pvVar1 + 0x4e8)) & 0x61008000) != 0)) {
    retail_status_set__11classWEAPONFi((void*)(pvVar1), (int)(4));
  }
  pvVar1 = *(void **)(((char*)self + 0x520));
  if ((pvVar1 != (void *)0x0) && ((*(unsigned long *)(((char*)pvVar1 + 0x4e8)) & 0x61008000) != 0)) {
    retail_status_set__11classWEAPONFi((void*)(pvVar1), (int)(4));
  }
  pvVar1 = *(void **)(((char*)self + 0x524));
  if ((pvVar1 != (void *)0x0) && ((*(unsigned long *)(((char*)pvVar1 + 0x4e8)) & 0x61008000) != 0)) {
    retail_status_set__11classWEAPONFi((void*)(pvVar1), (int)(4));
  }
  pvVar1 = *(void **)(((char*)self + 0x528));
  if ((pvVar1 != (void *)0x0) && ((*(unsigned long *)(((char*)pvVar1 + 0x4e8)) & 0x61008000) != 0)) {
    retail_status_set__11classWEAPONFi((void*)(pvVar1), (int)(4));
  }
  pvVar1 = *(void **)(((char*)self + 0x544));
  if ((pvVar1 != (void *)0x0) && ((*(unsigned long *)(((char*)pvVar1 + 0x4e8)) & 0x100000000) != 0)) {
    retail_status_set__11classWEAPONFi((void*)(pvVar1), (int)(4));
  }
  return;

}
