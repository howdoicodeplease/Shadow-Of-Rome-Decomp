extern "C" void retail_shadowmap_init__11classSHADOWFv(void*);

class classSHADOW {
public:
    void init();
};

void classSHADOW::init()
{
    unsigned int* self = (unsigned int*)this;

  *(unsigned int *)(((char*)self + 0x2000)) = 0;
  retail_shadowmap_init__11classSHADOWFv((void*)(self));
  *(unsigned int *)(((char*)self + 0x2004)) = 0x1f;
  *(unsigned char *)(((char*)self + 0x2008)) = 0;
  *(unsigned char *)(((char*)self + 0x2009)) = 1;
  return;

}
