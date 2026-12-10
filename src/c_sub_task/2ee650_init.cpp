extern unsigned char g_addr_555810[];
extern unsigned char g_addr_555920[];
extern unsigned char g_addr_567860[];
extern "C" void retail_data_init__8classMAPFi(void*, int);
extern "C" void retail_data_init__9classSHOPFv(void*);
extern "C" void retail_data_init__14classBIOGRAPHYFv(void*);

class classSUB_TASK {
public:
    void init();
};

void classSUB_TASK::init()
{
    unsigned int* self = (unsigned int*)this;

  retail_data_init__9classSHOPFv((void*)((void*)(void*)g_addr_555920));
  retail_data_init__8classMAPFi((void*)((void*)(void*)g_addr_555810), (int)(1));
  retail_data_init__14classBIOGRAPHYFv((void*)((void*)(void*)g_addr_567860));
  return;

}
