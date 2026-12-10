// Recovered from c_sub_task.cpp: chain at 0x2ee150, 336 bytes.
// small thread: classSUB_TASK::chain

#ifndef RECOVERED_CHAIN_CPP
#define RECOVERED_CHAIN_CPP

// classSUB_TASK::chain  0x2ee150  (336 bytes)  from c_sub_task.cpp
// Switch the sub task to screen `type` if that transition is allowed from
// the current one and no blocking flag is up; returns 1 when it chained.

class classTASK {
public:
    unsigned int status(unsigned int no);
    void chain(void *func);
};

class classSUB_TASK {
public:
    unsigned char _pad_0[0xfbc];
    unsigned char mType;        // +0xfbc
    unsigned char mType_old;    // +0xfbd
    unsigned char mChain_flag;  // +0xfbe
    int chain(unsigned char type);
};

extern classTASK DAT_004bd720;
extern unsigned int DAT_004ea170;

void Sub_task_main(void);

int classSUB_TASK::chain(unsigned char type)
{
    int ret = 0;

    if (!DAT_004bd720.status(2))
        return 0;
    if (!((mType == 7 && type == 0) || (mType == 0 && type == 2) || (mType == 0 && type == 8)
          || (mType == 8 && type == 0) || (mType == 7 && type == 3) || (mType == 3 && type == 7)
          || (mType == 2 && type == 0)))
        return 0;
    if (!(DAT_004ea170 & 0xffff8000)) {
        mType_old = mType;
        mType = type;
        ret = 1;
        mChain_flag = 1;
        DAT_004bd720.chain((void *)Sub_task_main);
    }
    return ret;
}

#endif
