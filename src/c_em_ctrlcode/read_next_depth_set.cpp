class EMC_THREAD_WORK {
public:
    signed char id;
    signed char resume_flag;
    signed char mask_flag;
    signed char reserved;
    signed char status;
    signed char read_depth;
    short sleep_timer;
    unsigned char* pCode_top_adr[8];
    unsigned char* pRead_adr[8];
    unsigned char* pSleep_adr;
    unsigned char* pResume_adr;
    unsigned int read_program_id[8];
    unsigned int thread_id[8];
    unsigned int data_no[8];
};

class classEM_CTRLCODE {
public:
    unsigned char pad0[0x5c4];
    EMC_THREAD_WORK* mpCurrent_thread;
    unsigned char pad1[0x600 - 0x5c8];
    unsigned char* read_next_depth_set(unsigned char* pAdr, unsigned int prog_id);
};

unsigned char* classEM_CTRLCODE::read_next_depth_set(unsigned char* pAdr, unsigned int prog_id)
{
    if (mpCurrent_thread->read_depth >= 7) {
        return 0;
    }
    mpCurrent_thread->read_depth++;
    mpCurrent_thread->pRead_adr[mpCurrent_thread->read_depth] = pAdr;
    mpCurrent_thread->pCode_top_adr[mpCurrent_thread->read_depth] =
        mpCurrent_thread->pRead_adr[mpCurrent_thread->read_depth];
    mpCurrent_thread->read_program_id[mpCurrent_thread->read_depth] = prog_id;
    return pAdr;
}
