extern "C" void retail_entry__12classPRIM_OTFPvUi(void*, void*, int);
extern unsigned char DAT_004f07f0;

class classCOMPLETE_DEMO_TASK {
public:
    void back_image_entry();
};

void classCOMPLETE_DEMO_TASK::back_image_entry()
{
    unsigned int* self = (unsigned int*)this;

  unsigned int uVar1;
  unsigned int *puVar2;
  
  uVar1 = *(unsigned int*)0x469f60;
  puVar2 = *(unsigned int **)0x4ecd3c;
  **(unsigned int **)0x4ecd3c = 0x80000000;
  puVar2[1] = 0x44380114;
  puVar2[4] = *(unsigned int *)(((char*)self + 0xc));
  *(unsigned short *)(puVar2 + 5) = 0;
  *(unsigned short *)(((char*)puVar2 + 0x16)) = 0;
  puVar2[2] = 0x80808080;
  puVar2[8] = 0x79007000;
  puVar2[9] = uVar1;
  puVar2[10] = 0x79009000;
  puVar2[0xb] = uVar1;
  puVar2[0xe] = 0x88007000;
  puVar2[0xf] = uVar1;
  puVar2[0x10] = 0x88009000;
  puVar2[0x11] = uVar1;
  puVar2[6] = 0;
  puVar2[7] = 0x2000;
  puVar2[0xc] = 0x1e000000;
  puVar2[0xd] = 0x1e002000;
  retail_entry__12classPRIM_OTFPvUi((void*)(&DAT_004f07f0), (void*)(puVar2), (int)(*(unsigned int*)0x469f64));
  *(unsigned int **)0x4ecd3c = puVar2 + 0x12;
  return;

}
