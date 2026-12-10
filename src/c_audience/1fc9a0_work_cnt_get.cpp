class classAUDIENCE {
public:
    int work_cnt_get(unsigned char id, unsigned char type, unsigned char kind);
};

int classAUDIENCE::work_cnt_get(unsigned char id, unsigned char type, unsigned char kind)
{
    unsigned int* self = (unsigned int*)this;

  int iVar1;
  int iVar2;
  unsigned char *pcVar3;
  
  pcVar3 = (unsigned char *)(((char*)self + 0x10));
  iVar1 = 0;
  iVar2 = 0;
  do {
    if ((((*pcVar3 != '\0') && ((id == 0xff || (id == pcVar3[1])))) &&
        ((type == 0xff || (type == pcVar3[2])))) &&
       ((kind == 0xff || (kind == pcVar3[3])))) {
      iVar1 = iVar1 + 1;
    }
    iVar2 = iVar2 + 1;
    pcVar3 = pcVar3 + 0x60;
  } while (iVar2 < 0x20);
  return iVar1;

}
