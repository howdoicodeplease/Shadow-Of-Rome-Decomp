extern "C" int ext_00125d58(int, int, int);

class classENEMY_MAN {
public:
    void em_flag_init();
};

void classENEMY_MAN::em_flag_init()
{
    unsigned int* self = (unsigned int*)this;

  ext_00125d58((int)(((char*)self + 0x21c)), (int)(0), (int)(0x20));
  ext_00125d58((int)(((char*)self + 0x23c)), (int)(0), (int)(4));
  return;

}
