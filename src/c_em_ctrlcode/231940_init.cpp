extern "C" int ext_00125d58(int, int, int);

class classEM_CTRLCODE {
public:
    void init(void* pRel_adr, void* pCmd_prog_adr, void* pReg_read_adr, void* pReg_write_adr);
};

void classEM_CTRLCODE::init(void* pRel_adr, void* pCmd_prog_adr, void* pReg_read_adr, void* pReg_write_adr)
{
    int* self = (int*)this;

  ext_00125d58((int)(self), (int)(0), (int)(0x63c));
  *(void **)self = pRel_adr;
  *(void **)(((char*)self + 4)) = pCmd_prog_adr;
  *(void **)(((char*)self + 8)) = pReg_read_adr;
  *(void **)(((char*)self + 0xc)) = pReg_write_adr;
  *(short *)(((char*)self + 0x5c8)) = 1;
  *(signed char *)(((char*)self + 0x24)) = 0;
  *(signed char *)(((char*)self + 0xd8)) = 1;
  *(signed char *)(((char*)self + 0x18c)) = 2;
  *(signed char *)(((char*)self + 0x240)) = 3;
  *(signed char *)(((char*)self + 0x2f4)) = 4;
  *(signed char *)(((char*)self + 0x3a8)) = 5;
  *(signed char *)(((char*)self + 0x45c)) = 6;
  *(signed char *)(((char*)self + 0x510)) = 7;
  *(char *)(((char*)self + 0x639)) = (char)*(short *)(((char*)self + 0x5c8));
  *(signed char *)(((char*)self + 0x63a)) = 0;
  return;

}
