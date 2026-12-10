extern unsigned char g_addr_4bd6c0[];
extern "C" void retail_free__9classHEAPFPv(void*, void*);

class classADJ_SCR {
public:
    void free();
};

void classADJ_SCR::free()
{
    unsigned int* self = (unsigned int*)this;
  unsigned char* self_bytes = (unsigned char*)self;

  *(unsigned int *)((self_bytes + 0x18)) = 0;
  *(unsigned int *)((self_bytes + 0x14)) = 0;
  if (*(void **)((self_bytes + 0x1c)) != (void *)0x0) {
    retail_free__9classHEAPFPv((void*)((void*)(void*)g_addr_4bd6c0), (void*)(*(void **)((self_bytes + 0x1c))));
    *(unsigned int *)((self_bytes + 0x1c)) = 0;
  }
  return;

}
