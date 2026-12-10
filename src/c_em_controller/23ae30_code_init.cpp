extern "C" int retail_emc_init_exec__16classEM_CTRLCODEFv(void*);
extern "C" int retail_code_adr_get__16classEM_CTRLCODEFUiUi(void*, int, int);

class classEM_CONTROLLER {
public:
    void code_init(unsigned int id);
};

void classEM_CONTROLLER::code_init(unsigned int id)
{
    unsigned int* self = (unsigned int*)this;

  retail_code_adr_get__16classEM_CTRLCODEFUiUi((void*)(self), (int)(0), (int)(id));
  retail_emc_init_exec__16classEM_CTRLCODEFv((void*)(self));
  return;

}
