extern unsigned char g_addr_4bd6c0[];
extern "C" void retail_free__9classHEAPFPv(void*, void*);

class classHIT {
public:
    void free();
};

void classHIT::free()
{
    unsigned int* self = (unsigned int*)this;
  unsigned char* self_bytes = (unsigned char*)self;

  *(unsigned int *)self = 0;
  *(unsigned int *)((self_bytes + 8)) = 0;
  if (*(void **)((self_bytes + 4)) != (void *)0x0) {
    retail_free__9classHEAPFPv((void*)((void*)(void*)g_addr_4bd6c0), (void*)(*(void **)((self_bytes + 4))));
    *(unsigned int *)((self_bytes + 4)) = 0;
  }
  return;

}
