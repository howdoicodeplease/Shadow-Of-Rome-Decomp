extern "C" int ext_00125ba0(int, int, int);
extern "C" void retail_Load_SaveData__13classSAVEDATAFv(void*);
extern "C" void retail_pl_reset_sub__13classSAVEDATAFv(void*);
extern unsigned char DAT_00551c00;
extern unsigned char DAT_00552f60;

class classSAVEDATA {
public:
    void Load_ContinueData();
};

void classSAVEDATA::Load_ContinueData()
{
    unsigned int* self = (unsigned int*)this;

  retail_pl_reset_sub__13classSAVEDATAFv((void*)(self));
  retail_Load_SaveData__13classSAVEDATAFv((void*)(self));
  ext_00125ba0((int)(&DAT_00551c00), (int)(&DAT_00552f60), (int)(0x1360));
  return;

}
