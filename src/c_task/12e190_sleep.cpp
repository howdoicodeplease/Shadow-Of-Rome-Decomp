extern "C" int SignalSema(void*);
extern "C" int SleepThread(void);

class classTASK {
public:
    void sleep(unsigned char Cnt);
};

void classTASK::sleep(unsigned char Cnt)
{
    unsigned int* self = (unsigned int*)this;

  *(unsigned char *)(*(int *)(((char*)self + 0x180)) + 5) = Cnt;
  *(unsigned char *)(*(int *)(((char*)self + 0x180)) + 4) = 1;
  SignalSema((void*)(*(unsigned int *)(((char*)self + 0x19c))));
  SleepThread();
  return;

}
