extern "C" int ext_00125d58(int, int, int);

class classRESOURCE {
public:
    void res_man_init(unsigned char flag);
};

void classRESOURCE::res_man_init(unsigned char flag)
{
  if (flag == 0) {
    *(short *)(((char*)this + 0xc)) = -1;
    *(unsigned short *)(((char*)this + 0xe)) = 0;
    *(short *)(((char*)this + 0x18)) = -1;
    *(unsigned short *)(((char*)this + 0x1a)) = 0;
    ext_00125d58((int)(((char*)this + 800)), (int)(0), (int)(0x3800));
    ext_00125d58((int)(((char*)this + 0x3b20)), (int)(0), (int)(0x38));
  }
  else {
    ext_00125d58((int)(((char*)this + 0x720)), (int)(0), (int)(0x400));
    *(unsigned int *)(((char*)this + 0x3b24)) = 0;
    ext_00125d58((int)(((char*)this + 0xb20)), (int)(0), (int)(0x400));
    *(unsigned int *)(((char*)this + 0x3b28)) = 0;
    ext_00125d58((int)(((char*)this + 0xf20)), (int)(0), (int)(0x400));
    *(unsigned int *)(((char*)this + 0x3b2c)) = 0;
    ext_00125d58((int)(((char*)this + 0x1b20)), (int)(0), (int)(0x400));
    *(unsigned int *)(((char*)this + 0x3b38)) = 0;
    ext_00125d58((int)(((char*)this + 0x1f20)), (int)(0), (int)(0x400));
    *(unsigned int *)(((char*)this + 0x3b3c)) = 0;
    ext_00125d58((int)(((char*)this + 0x2320)), (int)(0), (int)(0x400));
    *(unsigned int *)(((char*)this + 0x3b40)) = 0;
    ext_00125d58((int)(((char*)this + 0x2720)), (int)(0), (int)(0x400));
    *(unsigned int *)(((char*)this + 0x3b44)) = 0;
    ext_00125d58((int)(((char*)this + 0x2b20)), (int)(0), (int)(0x400));
    *(unsigned int *)(((char*)this + 0x3b48)) = 0;
    ext_00125d58((int)(((char*)this + 0x2f20)), (int)(0), (int)(0x400));
    *(unsigned int *)(((char*)this + 0x3b4c)) = 0;
    ext_00125d58((int)(((char*)this + 0x3720)), (int)(0), (int)(0x400));
    *(unsigned int *)(((char*)this + 0x3b54)) = 0;
    ext_00125d58((int)(((char*)this + 0x3320)), (int)(0), (int)(0x400));
    *(unsigned int *)(((char*)this + 0x3b50)) = 0;
  }
  return;

}
