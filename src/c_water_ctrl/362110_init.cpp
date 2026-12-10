extern unsigned char g_addr_5558a0[];
extern "C" int ext_00125d58(int, int, int);
extern "C" int retail_init__10classWATERFv(void*);

class classWATER_CTRL {
public:
    void init();
};

void classWATER_CTRL::init()
{
    unsigned int* self = (unsigned int*)this;

  ext_00125d58((int)(self), (int)(0), (int)(0x40));
  retail_init__10classWATERFv((void*)((void*)(void*)g_addr_5558a0));
  return;

}
