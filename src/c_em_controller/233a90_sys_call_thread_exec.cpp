extern "C" void retail_thread_reset__16classEM_CTRLCODEFi(void*, int);
extern "C" int retail_emc_main_sp3_exec__16classEM_CTRLCODEFv(void*);

class classEM_CONTROLLER {
public:
    int sys_call_thread_exec(int call_no);
};

int classEM_CONTROLLER::sys_call_thread_exec(int call_no)
{
    unsigned int* self = (unsigned int*)this;
  unsigned char* self_bytes = (unsigned char*)self;

  *(char *)((self_bytes + 0xba0)) = (char)call_no;
  *(unsigned char *)((self_bytes + 0xba1)) = 0;
  retail_thread_reset__16classEM_CTRLCODEFi((void*)(self), (int)(6));
  retail_emc_main_sp3_exec__16classEM_CTRLCODEFv((void*)(self));
  return (int)*(char *)((self_bytes + 0xba1));

}
