extern "C" int ext_00125d58(int, int, int);
extern "C" void retail_frame_free__9classVRAMFUc(void*, int);
extern "C" void retail_frame_init__9classVRAMFUc(void*, int);
extern unsigned char DAT_004ecd50;

struct RES_HEAD { char pad[0x31c]; unsigned int field31c; };

class classRESOURCE {
public:
    int player_resource_free();
};

int classRESOURCE::player_resource_free()
{
    unsigned int* self = (unsigned int*)this;

  RES_HEAD* head = (RES_HEAD*)self;
  if (head->field31c != 0) {
    head->field31c = 0;
  }
  retail_frame_free__9classVRAMFUc((void*)(&DAT_004ecd50), (int)(2));
  retail_frame_init__9classVRAMFUc((void*)(&DAT_004ecd50), (int)(2));
  ext_00125d58((int)(((char*)self + 0xb20)), (int)(0), (int)(0x400));
  *(unsigned int *)(((char*)self + 0x3b28)) = 0;
  ext_00125d58((int)(((char*)self + 0xf20)), (int)(0), (int)(0x400));
  *(unsigned int *)(((char*)self + 0x3b2c)) = 0;
  *(short *)(((char*)self + 0xc)) = -1;
  *(unsigned short *)(((char*)self + 0xe)) = 0;
  *(short *)(((char*)self + 0x18)) = -1;
  *(unsigned short *)(((char*)self + 0x1a)) = 0;
  return 0;

}
