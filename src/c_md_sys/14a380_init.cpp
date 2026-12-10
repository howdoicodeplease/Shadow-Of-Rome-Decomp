extern "C" void retail_Dma_ot_init__FP5QWORDUi(void*, int);

class classMD_SYS {
public:
    void init();
};

void classMD_SYS::init()
{
    unsigned int* self = (unsigned int*)this;

  retail_Dma_ot_init__FP5QWORDUi((void*)((void *)(((char*)self + 0x10))), (int)(0x401));
  retail_Dma_ot_init__FP5QWORDUi((void*)((void *)(((char*)self + 0x4020))), (int)(0x401));
  retail_Dma_ot_init__FP5QWORDUi((void*)((void *)(((char*)self + 0x8030))), (int)(0x201));
  retail_Dma_ot_init__FP5QWORDUi((void*)((void *)(((char*)self + 0xa040))), (int)(0x201));
  retail_Dma_ot_init__FP5QWORDUi((void*)((void *)(((char*)self + 0xc050))), (int)(0x101));
  retail_Dma_ot_init__FP5QWORDUi((void*)((void *)(((char*)self + 0xd060))), (int)(0x101));
  retail_Dma_ot_init__FP5QWORDUi((void*)((void *)(((char*)self + 0xe070))), (int)(0x101));
  retail_Dma_ot_init__FP5QWORDUi((void*)((void *)(((char*)self + 0xf080))), (int)(0x101));
  *(unsigned int *)self = 4000;
  *(unsigned int *)(((char*)self + 4)) = 3000;
  *(unsigned int *)(((char*)self + 8)) = 0x7a;
  return;

}
