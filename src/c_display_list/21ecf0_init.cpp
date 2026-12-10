extern "C" void retail_Dma_ot_init__FP5QWORDUi(void*, int);

class classDISPLAY_LIST {
public:
    void init();
};

void classDISPLAY_LIST::init()
{
    unsigned int* self = (unsigned int*)this;

  retail_Dma_ot_init__FP5QWORDUi((void*)(self), (int)(0x15));
  retail_Dma_ot_init__FP5QWORDUi((void*)((void *)(((char*)self + 0x150))), (int)(0x15));
  return;

}
