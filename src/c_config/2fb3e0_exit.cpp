extern unsigned char g_addr_4ea168[];
extern unsigned char g_addr_4ecd50[];
extern "C" void retail_frame_free__9classVRAMFUc(void*, int);
extern "C" void retail_frame_init__9classVRAMFUc(void*, int);

class classCONFIG {
public:
    void exit();
};

void classCONFIG::exit()
{
    unsigned int* self = (unsigned int*)this;

  *(unsigned char *)(((char*)self + 0xd)) = 0;
  *(unsigned int*)(unsigned int*)g_addr_4ea168 = *(unsigned int*)(unsigned int*)g_addr_4ea168 & 0xffff7fff;
  retail_frame_free__9classVRAMFUc((void*)((void*)(void*)g_addr_4ecd50), (int)(9));
  retail_frame_init__9classVRAMFUc((void*)((void*)(void*)g_addr_4ecd50), (int)(9));
  return;

}
