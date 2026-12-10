typedef struct EMPLOT_INDICATE_AREA_WORK EMPLOT_INDICATE_AREA_WORK;
class classEMNPC_CORE {
public:
    void indicate_attr_set(EMPLOT_INDICATE_AREA_WORK* pIndicate);
};

void classEMNPC_CORE::indicate_attr_set(EMPLOT_INDICATE_AREA_WORK* pIndicate)
{
    unsigned int* self = (unsigned int*)this;

  unsigned int uVar1;
  
  if (pIndicate != (void *)0x0) {
    uVar1 = *(unsigned int *)(((char*)pIndicate + 8));
    if ((uVar1 & 2) != 0) {
      *(unsigned char *)(((char*)self + 0x4cd)) = 1;
    }
    if ((uVar1 & 4) != 0) {
      *(unsigned char *)(((char*)self + 0x6fa)) = 1;
    }
  }
  return;

}
