class classADJ_SCR {
public:
    void offset_set(float x, float y, float z, int no);
};

void classADJ_SCR::offset_set(float x, float y, float z, int no)
{
    unsigned int* self = (unsigned int*)this;

  int iVar1;
  
  iVar1 = *(int *)(((char*)self + 0x1c)) + no * 0x50;
  if ((*(int *)(((char*)self + 0x1c)) != 0) && (no < *(int *)(((char*)self + 0x18)))) {
    *(float *)(iVar1 + 0x40) = x;
    *(float *)(iVar1 + 0x44) = y;
    *(float *)(iVar1 + 0x48) = z;
    *(unsigned int *)(iVar1 + 0x4c) = 0;
  }
  return;

}
