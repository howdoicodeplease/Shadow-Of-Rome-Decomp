extern "C" int ext_00125ba0(int, int, int);
extern "C" void retail_Load_SaveData__13classSAVEDATAFv(void*);
extern unsigned char DAT_00551c00;
extern unsigned char DAT_005542c0;

class classSAVEDATA {
public:
    void Load_RestartData();
};

void classSAVEDATA::Load_RestartData()
{
    unsigned int* self = (unsigned int*)this;

  retail_Load_SaveData__13classSAVEDATAFv((void*)(self));
  ext_00125ba0((int)(&DAT_00551c00), (int)(&DAT_005542c0), (int)(0x1360));
  return;

}
