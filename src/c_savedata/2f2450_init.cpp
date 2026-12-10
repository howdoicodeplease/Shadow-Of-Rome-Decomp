extern unsigned char g_addr_551400[];
extern "C" void retail_reset__13classSAVEDATAFv(void*);
extern "C" void retail_init__15classCONFIGDATAFv(void*);

class classSAVEDATA {
public:
    void init();
};

void classSAVEDATA::init()
{
    unsigned int* self = (unsigned int*)this;

  retail_init__15classCONFIGDATAFv((void*)((void*)(void*)g_addr_551400));
  retail_reset__13classSAVEDATAFv((void*)(self));
  return;

}
