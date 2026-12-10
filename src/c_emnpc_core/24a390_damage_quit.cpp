extern "C" void retail_die_start__15classEMNPC_COREFi(void*, int);

class classEMNPC_CORE {
public:
    void damage_quit(int flag);
};

void classEMNPC_CORE::damage_quit(int flag)
{
    unsigned int* self = (unsigned int*)this;

  *(unsigned char *)(((char*)self + 0x66f)) = 0;
  *(unsigned char *)(((char*)self + 0x72c)) = 0;
  *(unsigned char *)(((char*)self + 0x7ca)) = 0;
  if (*(short *)(((char*)self + 0x382)) < 0) {
    retail_die_start__15classEMNPC_COREFi((void*)(self), (int)(0));
  }
  else {
    *(unsigned char *)(((char*)self + 0x15)) = 1;
    *(unsigned char *)(((char*)self + 0x16)) = 0;
    *(unsigned char *)(((char*)self + 0x17)) = 0;
    if (flag != 0) {
      *(unsigned int *)(((char*)self + 0x738)) = 0;
    }
    *(unsigned char *)(((char*)self + 0x48c)) = 0;
    *(unsigned char *)(((char*)self + 0x4c9)) = 0;
    *(unsigned char *)(((char*)self + 0x756)) = 0;
  }
  return;

}
