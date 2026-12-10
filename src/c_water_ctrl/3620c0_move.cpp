extern unsigned char g_addr_4ea170[];
extern unsigned char g_addr_5558a0[];
extern "C" void retail_draw__10classWATERFv(void*);
extern "C" void retail_move__10classWATERFv(void*);
extern "C" void retail_setImpulse__15classWATER_CTRLFv(void*);

class classWATER_CTRL {
public:
    void move();
};

void classWATER_CTRL::move()
{
    unsigned int* self = (unsigned int*)this;

  if ((*(unsigned int*)(unsigned int*)g_addr_4ea170 & 0x10000000) == 0) {
    retail_setImpulse__15classWATER_CTRLFv((void*)(self));
  }
  retail_move__10classWATERFv((void*)((void*)(void*)g_addr_5558a0));
  retail_draw__10classWATERFv((void*)((void*)(void*)g_addr_5558a0));
  return;

}
