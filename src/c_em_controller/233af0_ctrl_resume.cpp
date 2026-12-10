extern "C" void retail_reserved_thread_chg__16classEM_CTRLCODEFv(void*);
extern "C" void retail_run_thread_signal__16classEM_CTRLCODEFv(void*);
extern "C" void retail_task_wait_break__16classEM_CTRLCODEFP15EMC_THREAD_WORK(void*, void*);

class classEM_CONTROLLER {
public:
    void ctrl_resume();
};

void classEM_CONTROLLER::ctrl_resume()
{
    unsigned int* self = (unsigned int*)this;

  retail_run_thread_signal__16classEM_CTRLCODEFv((void*)(self));
  retail_task_wait_break__16classEM_CTRLCODEFP15EMC_THREAD_WORK((void*)(self), (void*)0);
  *(unsigned int *)(((char*)self + 0x630)) = 0;
  *(unsigned char *)(((char*)self + 0x699)) = 0;
  retail_reserved_thread_chg__16classEM_CTRLCODEFv((void*)(self));
  return;

}
