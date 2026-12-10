typedef struct data_id data_id;
class classMESS_SEQ {
public:
    int seq_entry(unsigned int* pDat, unsigned int data_id);
};

int classMESS_SEQ::seq_entry(unsigned int* pDat, unsigned int data_id)
{
    unsigned int* self = (unsigned int*)this;

  int iVar1;
  
  if (data_id < 4) {
    iVar1 = 0;
    *(void **)((int)self + data_id * 4) = pDat;
  }
  else {
    iVar1 = -1;
  }
  return iVar1;

}
