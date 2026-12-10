extern "C" int ext_00125d58(int, int, int);
extern "C" void* retail_create__11classSCREFCF9SCREFC_IDb(void*, int, int);

class classSCREFC {
public:
    void init();
};

void classSCREFC::init()
{
    unsigned int* self = (unsigned int*)this;

  ext_00125d58((int)(self), (int)(0), (int)(0x2000));
  ext_00125d58((int)(((char*)self + 0x2000)), (int)(0), (int)(0x5400));
  ext_00125d58((int)(((char*)self + 0x7808)), (int)(0), (int)(0x14));
  ext_00125d58((int)(((char*)self + 0x7800)), (int)(0), (int)(8));
  ext_00125d58((int)(((char*)self + 0x7820)), (int)(0), (int)(0x30));
  ext_00125d58((int)(((char*)self + 0x7850)), (int)(0), (int)(0x60));
  *(unsigned int *)(((char*)self + 0x78c0)) = 0;
  *(unsigned int *)(((char*)self + 0x78cc)) = 0;
  *(unsigned int *)(((char*)self + 0x78c4)) = 0xe0;
  *(unsigned int *)(((char*)self + 0x78c8)) = 0x200;
  *(unsigned int *)(((char*)self + 0x78b8)) = 0;
  *(unsigned int *)(((char*)self + 0x78b4)) = 8;
  *(unsigned char *)(((char*)self + 0x7846)) = 1;
  *(unsigned char *)(((char*)self + 0x7844)) = 0;
  *(unsigned char *)(((char*)self + 0x7845)) = 0;
  *(unsigned int *)(((char*)self + 0x78d0)) = 0x1efc;
  retail_create__11classSCREFCF9SCREFC_IDb((void*)(self), (int)(1), (int)(0));
  return;

}
