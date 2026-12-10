extern "C" int retail_init__12classANM_SPRFv(void*);

class classBIOGRAPHY {
public:
    void data_init();
};

void classBIOGRAPHY::data_init()
{
    unsigned int* self = (unsigned int*)this;

  retail_init__12classANM_SPRFv((void*)(self));
  *(unsigned char *)(((char*)self + 0xfb8)) = 0;
  return;

}
