// Recovered from c_free_man.cpp: free_man_sort at 0x2f05d0, 348 bytes.
// small thread: classFREE_MAN::free_man_sort

#ifndef RECOVERED_FREE_MAN_SORT_CPP
#define RECOVERED_FREE_MAN_SORT_CPP

// classFREE_MAN::free_man_sort  0x2f05d0  (348 bytes)  from c_free_man.cpp
// Prepare the free-area stack for loading file_id into pBuf: find the
// file's stack slot, reset the blank area, and compact the stack (adding
// a new slot only when allock_flag allows it).  -1 on failure.

class classHEAP {
public:
    unsigned int *malloc(unsigned int size, int align);
    void free(void *p);
};

struct FREE_STACK {
    unsigned char _pad_0[4];
    unsigned int file_id;           // +0x4
    unsigned char _pad_8[8];
};

class classFREE_MAN {
public:
    FREE_STACK mStack[32];          // +0x0
    unsigned char mStack_cnt;       // +0x200
    unsigned char mTmp_cnt;         // +0x201
    signed char mReq_stack_no;      // +0x202
    signed char mBlank_stack_no;    // +0x203
    unsigned char *mpBlank_begin;   // +0x204
    unsigned char *mpBlank_end;     // +0x208
    int free_man_sort(unsigned char *pBuf, unsigned int file_id, unsigned short, unsigned short allock_flag);
    int free_sort_sub(unsigned char *pBuf, unsigned int file_id, unsigned char *pCopy, unsigned char add);
};

extern classHEAP DAT_004bd6c0;

int classFREE_MAN::free_man_sort(unsigned char *pBuf, unsigned int file_id, unsigned short, unsigned short allock_flag)
{
    unsigned char *pCopy;
    int cnt;
    int ret;

    mTmp_cnt = 0;
    mReq_stack_no = -1;
    ret = 0;
    if ((pCopy = (unsigned char *)DAT_004bd6c0.malloc(2048, 64)) == 0)
        return -1;
    for (cnt = 0; cnt < mStack_cnt; cnt++) {
        if (file_id == mStack[cnt].file_id) {
            mReq_stack_no = cnt;
            break;
        }
    }
    mBlank_stack_no = 0;
    mpBlank_begin = (unsigned char *)0x1c12000;
    mpBlank_end = pBuf;
    if (mReq_stack_no != mBlank_stack_no) {
        if (mReq_stack_no < 0) {
            if (allock_flag == 0)
                ret = -1;
            else
                ret = free_sort_sub(pBuf, file_id, pCopy, 1);
        } else {
            free_sort_sub(pBuf, file_id, pCopy, 0);
        }
    }
    DAT_004bd6c0.free(pCopy);
    return ret;
}

#endif
