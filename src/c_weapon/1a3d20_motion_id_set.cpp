extern "C" int retail_Wep_motion_id_search__FP14classCHARACTERi(void*, int);

class classWEAPON {
public:
    void motion_id_set(int wep_id0);
};

void classWEAPON::motion_id_set(int wep_id0)
{
    unsigned int* self = (unsigned int*)this;

  char cVar1;
  void *pvVar2;
  unsigned char uVar3;
  int iVar4;
  
  pvVar2 = *(void **)(((char*)self + 900));
  iVar4 = retail_Wep_motion_id_search__FP14classCHARACTERi((void*)(pvVar2), (int)(wep_id0));
  cVar1 = *(char *)(((char*)self + 0x395));
  uVar3 = (unsigned char)iVar4;
  if (cVar1 == '\0') {
    *(unsigned char *)(((char*)pvVar2 + 0x4e3)) = iVar4;
  }
  else if (cVar1 == '\x01') {
    *(unsigned char *)(((char*)pvVar2 + 0x4e4)) = iVar4;
  }
  else if (cVar1 == '\x02') {
    *(unsigned char *)(((char*)pvVar2 + 0x4e5)) = iVar4;
  }
  else if (cVar1 == '\x03') {
    *(unsigned char *)(((char*)pvVar2 + 0x4e6)) = iVar4;
  }
  return;

}
