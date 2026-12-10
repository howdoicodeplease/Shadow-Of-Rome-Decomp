extern "C" void retail_Load_SaveData__13classSAVEDATAFv(void*);
extern "C" void retail_pl_reset_sub__13classSAVEDATAFv(void*);

class classSAVEDATA {
public:
    void pl_body_reset();
};

void classSAVEDATA::pl_body_reset()
{
    unsigned int* self = (unsigned int*)this;

  retail_pl_reset_sub__13classSAVEDATAFv((void*)(self));
  retail_Load_SaveData__13classSAVEDATAFv((void*)(self));
  return;

}
