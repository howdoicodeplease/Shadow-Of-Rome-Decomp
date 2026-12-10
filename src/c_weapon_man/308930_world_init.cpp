extern "C" int ext_00125d58(int, int, int);
extern "C" void retail_unit_clear__19classWORLD_UNIT_MANFi(void*, int);
extern unsigned char DAT_00526aa0;
extern unsigned char DAT_005522a4;

class classWEAPON_MAN {
public:
    void world_init();
};

void classWEAPON_MAN::world_init()
{
    unsigned int* self = (unsigned int*)this;

  retail_unit_clear__19classWORLD_UNIT_MANFi((void*)(&DAT_00526aa0), (int)(0x44));
  ext_00125d58((int)(&DAT_005522a4), (int)(0), (int)(0x200));
  *(unsigned int *)self = 0;
  return;

}
