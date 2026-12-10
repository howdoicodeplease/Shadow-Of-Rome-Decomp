extern "C" void retail_frame_free__9classVRAMFUc(void*, int);
extern "C" void retail_frame_init__9classVRAMFUc(void*, int);
extern "C" void retail_se_call__FUiUiPfUiScUc(int, int, void*, int, int, int);
extern unsigned char DAT_004ecd50;

class classBIOGRAPHY {
public:
    void exit();
};

void classBIOGRAPHY::exit()
{
    unsigned int* self = (unsigned int*)this;

  *(unsigned int*)0x4ea168 = *(unsigned int*)0x4ea168 & 0xffff7fff;
  retail_frame_free__9classVRAMFUc((void*)(&DAT_004ecd50), (int)(9));
  retail_frame_init__9classVRAMFUc((void*)(&DAT_004ecd50), (int)(9));
  *(unsigned int*)0x4ea168 = *(unsigned int*)0x4ea168 | 0x10000;
  retail_se_call__FUiUiPfUiScUc((int)(0x8000400), (int)((unsigned int)self), (void*)0, (int)(0), (int)(0), (int)(0));
  return;

}
